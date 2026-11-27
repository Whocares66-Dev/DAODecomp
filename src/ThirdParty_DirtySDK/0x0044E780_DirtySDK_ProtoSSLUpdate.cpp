// Connection and SSL 3.0 handshake state machine of ProtoSSL: resolve, connect, then pump the handshake records.
#include <string.h>
#include "DirtySDK/Crypt.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

extern unsigned char g_ssl3MacPad1[];
extern unsigned char g_ssl3MacPad2[];
extern char g_ssl3SenderServer[];
extern unsigned char g_sslCipherSuites[];

// Lookup record of SocketLookup: +4 the resolved address (0 on failure), +8 done test, +0xc release.
struct SocketLookupRec {
    int pad0;
    unsigned int address;
    int (__cdecl *done)(SocketLookupRec* rec);
    void (__cdecl *release)(SocketLookupRec* rec);
};

// The session block hung off the connection at +0x124.
struct ProtoSSLSession {
    char pad0[4];
    union {
        int writeSeq;
        unsigned char writeSeqBytes[4];
    };
    int sendDone;
    int sendLength;
    int readSeq;
    int recvDone;
    int recvLength;
    int recvProcessed;
    const unsigned char* suite;
    unsigned char clientRandom[0x20];
    unsigned char serverRandom[0x20];
    char pad64[0x30];
    unsigned char master[0x30];
    char padC4[0x148 - 0xc4];
    const char* macKey;
    const unsigned char* readKey;
    const unsigned char* writeKey;
    unsigned char md5[0x5c];
    unsigned char sha1[0x5c];
    unsigned char arc4Read[0x102];
    unsigned char arc4Write[0x102];
    unsigned char cert[0x958 - 0x410];
    unsigned char sendData[0x4000];
    unsigned char recvData[0x100];
};

struct ProtoSSLRef {
    SocketRec* sock;
    SocketLookupRec* lookup;
    char pad8[0x104];
    unsigned char addr[16];
    int state;
    int error;
    ProtoSSLSession* session;
};

// Builds one record in the session block's send buffer: header bytes (length in eax, pointer in edx), then the payload.
static int ProtoSSLBuildRecord(ProtoSSLRef* ssl, char type, const unsigned char* header, unsigned int headerLength, const unsigned char* payload, unsigned int payloadLength)
{
    ProtoSSLSession* session = ssl->session;
    unsigned char* body = &session->sendData[5];
    session->sendData[0] = type;
    session->sendData[1] = 3;
    session->sendData[2] = 0;
    memcpy(body, header, headerLength);
    memcpy(body + headerLength, payload, payloadLength);
    int total = headerLength + payloadLength;
    if (type == 0x16) {
        CryptMD5Update((CryptMD5*)session->md5, (const char*)body, total);
        CryptSha1Update((CryptSha1*)session->sha1, body, total);
    }
    int state = ssl->state;
    if (state >= 0x18 && ssl->state <= 0x1e && session->suite != 0) {
        struct {
            unsigned char seqHi0, seqHi1, seqHi2, seqHi3, seq0, seq1, seq2, seq3, type, lenHi, lenLo;
        } mac;
        unsigned int digest[5];
        unsigned int ctx[23];
        mac.seq0 = session->writeSeqBytes[3];
        mac.seq1 = session->writeSeqBytes[2];
        mac.seq2 = session->writeSeqBytes[1];
        mac.seq3 = session->writeSeqBytes[0];
        mac.seqHi0 = 0;
        mac.seqHi1 = 0;
        mac.seqHi2 = 0;
        mac.seqHi3 = 0;
        mac.type = session->sendData[0];
        mac.lenHi = (unsigned char)(total >> 8);
        mac.lenLo = (unsigned char)total;
        const unsigned char* suite = session->suite;
        if (suite[4] == 0x10) {
            CryptMD5Init((CryptMD5*)ctx);
            CryptMD5Update((CryptMD5*)ctx, session->macKey, 0x10);
            CryptMD5Update((CryptMD5*)ctx, (const char*)g_ssl3MacPad1, 0x30);
            CryptMD5Update((CryptMD5*)ctx, (const char*)&mac, 0xb);
            CryptMD5Update((CryptMD5*)ctx, (const char*)body, total);
            CryptMD5Final((CryptMD5*)ctx, (unsigned char*)digest, 0x10);
            CryptMD5Init((CryptMD5*)ctx);
            CryptMD5Update((CryptMD5*)ctx, session->macKey, 0x10);
            CryptMD5Update((CryptMD5*)ctx, (const char*)g_ssl3MacPad2, 0x30);
            CryptMD5Update((CryptMD5*)ctx, (const char*)digest, 0x10);
            CryptMD5Final((CryptMD5*)ctx, body + total, 0x10);
            total += 0x10;
        }
        if (session->suite[4] == 0x14) {
            CryptSha1Init((CryptSha1*)ctx);
            CryptSha1Update((CryptSha1*)ctx, session->macKey, 0x14);
            CryptSha1Update((CryptSha1*)ctx, g_ssl3MacPad1, 0x28);
            CryptSha1Update((CryptSha1*)ctx, &mac, 0xb);
            CryptSha1Update((CryptSha1*)ctx, body, total);
            CryptSha1Final((CryptSha1*)ctx, (unsigned char*)digest, 0x14);
            CryptSha1Init((CryptSha1*)ctx);
            CryptSha1Update((CryptSha1*)ctx, session->macKey, 0x14);
            CryptSha1Update((CryptSha1*)ctx, g_ssl3MacPad2, 0x28);
            CryptSha1Update((CryptSha1*)ctx, digest, 0x14);
            CryptSha1Final((CryptSha1*)ctx, body + total, 0x14);
            total += 0x14;
        }
        if (session->suite[3] == 1)
            CryptArc4Apply((CryptArc4*)session->arc4Write, body, total);
    }
    session->writeSeq += 1;
    session->sendData[4] = (unsigned char)total;
    session->sendData[3] = (unsigned char)(total >> 8);
    session->sendLength = total + 5;
    session->sendDone = 0;
    return 0;
}

// Finds the next handshake message of the given type in the received record (type byte, 3-byte length): returns a pointer to its body and advances the read position, or 0.
static unsigned char* ProtoSSLFindHandshakeMessage(ProtoSSLRef* ssl, int type)
{
    ProtoSSLSession* s = ssl->session;
    int pos = s->recvProcessed;
    if (s->recvData[pos] != (unsigned char)type)
        return 0;
    int size = (s->recvData[pos + 1] << 16) | (s->recvData[pos + 2] << 8) | s->recvData[pos + 3];
    if (s->recvProcessed + 4 + size > s->recvLength)
        return 0;
    s->recvProcessed += 4 + size;
    return &s->recvData[pos + 4];
}

// Parses the server hello: version 3.0, copies the 32-byte server random into the session, and stores a pointer to the chosen cipher suite's entry. Returns 0x15, or 0x1004 on a bad version.
static int ProtoSSLParseServerHello(ProtoSSLRef* ssl, unsigned char* buf)
{
    ProtoSSLSession* session = ssl->session;
    int i;
    if (buf[0] == 3 && buf[1] == 0) {
        buf += 2;
        memcpy(session->serverRandom, buf, 32);
        buf += 32;
        buf += *buf + 1;
        session->suite = 0;
        for (i = 0; i < 2; ++i) {
            if (buf[0] == g_sslCipherSuites[i * 5] && buf[1] == g_sslCipherSuites[i * 5 + 1]) {
                session->suite = g_sslCipherSuites + i * 5;
                break;
            }
        }
        return 0x15;
    }
    return 0x1004;
}

// Handles a TLS Certificate handshake message: checks the chain length, parses the chain.
static int ProtoSSLHandleCertificate(ProtoSSLRef* ssl, unsigned char* buf)
{
    ProtoSSLSession* session = ssl->session;
    int length = (buf[3] << 16) | (buf[4] << 8) | buf[5];
    int chain = (buf[0] << 16) | (buf[1] << 8) | buf[2];
    if (length > chain - 3)
        return 0x1004;
    int r = ProtoSSLParseCertificate(ssl, session->cert, buf + 6, length);
    return ((r >= 0) - 1 & 0xfee) + 0x15;
}

// Sets up the RC4 write cipher from the session key, sends the change-cipher-spec record and resets the write sequence; returns state 0x18.
static int ProtoSSLActivateWriteCipher(ProtoSSLRef* ssl)
{
    ProtoSSLSession* session = ssl->session;
    CryptArc4Init((CryptArc4*)session->arc4Write, session->writeKey, 16, 1);
    unsigned char one[4];
    one[0] = 1;
    ProtoSSLBuildRecord(ssl, 0x14, one, 1, 0, 0);
    session->writeSeq = 0;
    return 0x18;
}

// Sets up the RC4 read cipher from the session key and resets the read sequence; returns state 0x1A.
static int ProtoSSLActivateReadCipher(ProtoSSLRef* ssl)
{
    ProtoSSLSession* session = ssl->session;
    CryptArc4Init((CryptArc4*)session->arc4Read, session->readKey, 16, 1);
    session->readSeq = 0;
    return 0x1a;
}

// Checks the server's Finished message (MD5 and SHA-1 of the transcript with the 'SRVR' label); returns 0x1E or 0x1004.
static int ProtoSSLVerifyServerFinished(ProtoSSLRef* ssl, const unsigned char* msg)
{
    ProtoSSLSession* session = ssl->session;
    struct { int a[5]; } digestWork;
    struct { int a[4]; } md5outWork;
    struct { int a[5]; } sha1outWork;
    unsigned char* digest = (unsigned char*)&digestWork;
    unsigned char* md5out = (unsigned char*)&md5outWork;
    unsigned char* sha1out = (unsigned char*)&sha1outWork;
    struct { int a[23]; } md5;
    struct { int a[23]; } sha1;
    memcpy(&md5, session->md5, sizeof(md5));
    CryptMD5Update((CryptMD5*)&md5, g_ssl3SenderServer, 4);
    CryptMD5Update((CryptMD5*)&md5, (const char*)session->master, 0x30);
    CryptMD5Update((CryptMD5*)&md5, (const char*)g_ssl3MacPad1, 0x30);
    CryptMD5Final((CryptMD5*)&md5, digest, 0x10);
    CryptMD5Init((CryptMD5*)&md5);
    CryptMD5Update((CryptMD5*)&md5, (const char*)session->master, 0x30);
    CryptMD5Update((CryptMD5*)&md5, (const char*)g_ssl3MacPad2, 0x30);
    CryptMD5Update((CryptMD5*)&md5, (const char*)digest, 0x10);
    CryptMD5Final((CryptMD5*)&md5, md5out, 0x10);
    memcpy(&sha1, session->sha1, sizeof(sha1));
    CryptSha1Update((CryptSha1*)&sha1, g_ssl3SenderServer, 4);
    CryptSha1Update((CryptSha1*)&sha1, session->master, 0x30);
    CryptSha1Update((CryptSha1*)&sha1, g_ssl3MacPad1, 0x28);
    CryptSha1Final((CryptSha1*)&sha1, digest, 0x14);
    CryptSha1Init((CryptSha1*)&sha1);
    CryptSha1Update((CryptSha1*)&sha1, session->master, 0x30);
    CryptSha1Update((CryptSha1*)&sha1, g_ssl3MacPad2, 0x28);
    CryptSha1Update((CryptSha1*)&sha1, digest, 0x14);
    CryptSha1Final((CryptSha1*)&sha1, sha1out, 0x14);
    if (memcmp(md5out, msg, 16) != 0)
        return 0x1004;
    if (memcmp(sha1out, msg + 16, 20) != 0)
        return 0x1004;
    return 0x1e;
}

// FUNCTION: 0x0044E780
void __cdecl ProtoSSLUpdate(ProtoSSLRef* ssl)
{
    struct { unsigned char b0, b1, b2, b3; } alert;
    int progress;
    ProtoSSLSession* buf = ssl->session;

    if (ssl->state == 1 && ssl->lookup->done(ssl->lookup)) {
        SocketLookupRec* host = ssl->lookup;
        if (host->address == 0) {
            ssl->state = 0x1001;
        } else {
            ssl->state = 2;
            unsigned int a = host->address;
            ssl->addr[7] = (unsigned char)a;
            a >>= 8;
            ssl->addr[6] = (unsigned char)a;
            a >>= 8;
            ssl->addr[5] = (unsigned char)a;
            a >>= 8;
            ssl->addr[4] = (unsigned char)a;
        }
        host->release(host);
        ssl->lookup = 0;
    }
    if (ssl->state == 2) {
        SocketConnect(ssl->sock, (const sockaddr*)ssl->addr, 16);
        ssl->state = 3;
    }
    if (ssl->state == 3) {
        int r = SocketInfo(ssl->sock, 0x73746174, 0, 0, 0);
        if (r > 0) {
            ssl->state = buf ? 0x14 : 0x1f;
            ssl->error = 0;
        }
        if (r < 0) {
            ssl->state = 0x1002;
            ssl->error = 1;
        }
    }
    if (ssl->sock) {
        do {
            int st = ssl->state;
            if (st < 0x14 || st > 0x1e)
                break;
            progress = 0;
            if (buf->sendDone == buf->sendLength) {
                if (st == 0x14)
                    ssl->state = ProtoSSLSendClientHello(ssl);
                else if (st == 0x16)
                    ssl->state = ProtoSSLSendClientKeyExchange(ssl);
                else if (st == 0x17)
                    ssl->state = ProtoSSLActivateWriteCipher(ssl);
                else if (st == 0x18)
                    ssl->state = ProtoSSLSendFinished(ssl);
            }
            if (buf->sendDone < buf->sendLength) {
                int r = SocketSendto(ssl->sock, (const char*)&buf->sendData[buf->sendDone], buf->sendLength - buf->sendDone, 0, 0, 0);
                if (r > 0) {
                    buf->sendDone += r;
                    progress = 1;
                }
                if (buf->sendDone == buf->sendLength) {
                    buf->sendLength = 0;
                    buf->sendDone = 0;
                }
            }
            if (buf->recvLength < 5) {
                int r = SocketRecvfrom(ssl->sock, (char*)&buf->recvData[buf->recvLength], 5 - buf->recvLength, 0, 0, 0);
                if (r > 0) {
                    buf->recvLength += r;
                    buf->recvDone = buf->recvLength;
                }
                if (r < 0)
                    ssl->error = 1;
            }
            if (buf->recvLength == 5) {
                if (buf->recvData[1] != 3 || buf->recvData[2] != 0) {
                    buf->recvData[3] = 0;
                    buf->recvData[4] = 0;
                }
                buf->recvLength = ((buf->recvData[3] << 8) | buf->recvData[4]) + 5;
            }
            if (buf->recvDone < buf->recvLength) {
                int r = SocketRecvfrom(ssl->sock, (char*)&buf->recvData[buf->recvDone], buf->recvLength - buf->recvDone, 0, 0, 0);
                if (r > 0) {
                    buf->recvDone += r;
                    progress = 1;
                    if (buf->recvDone == buf->recvLength)
                        r = (int)ProtoSSLProcessRecord(ssl);
                }
                if (r < 0)
                    ssl->error = 1;
            }
            if (buf->recvDone == buf->recvLength && buf->recvProcessed < buf->recvLength) {
                unsigned char type = buf->recvData[0];
                if (type == 0x15) {
                    if (buf->recvData[5] == 1 && buf->recvData[6] == 0) {
                        ssl->error = 1;
                        buf->recvProcessed = 0;
                        buf->recvLength = 0;
                        buf->recvDone = 0;
                    } else {
                        ssl->state = 0x1004;
                    }
                } else {
                    int s = ssl->state;
                    int ns;
                    if (s == 0x15) {
                        unsigned char* hello = ProtoSSLFindHandshakeMessage(ssl, 2);
                        if (hello) {
                            ns = ProtoSSLParseServerHello(ssl, hello);
                        } else {
                            unsigned char* cert = ProtoSSLFindHandshakeMessage(ssl, 0xb);
                            if (cert) {
                                ns = ProtoSSLHandleCertificate(ssl, cert);
                            } else {
                                unsigned char* done = ProtoSSLFindHandshakeMessage(ssl, 0xc);
                                if (done) {
                                    ns = *done == 1 ? 0x15 : 0x1004;
                                } else {
                                    if (ProtoSSLFindHandshakeMessage(ssl, 0xd)) {
                                        alert.b0 = 1;
                                        alert.b1 = 0x29;
                                        ProtoSSLBuildRecord(ssl, 0x15, &alert.b0, 2, 0, 0);
                                    } else if (ProtoSSLFindHandshakeMessage(ssl, 0xe)) {
                                        ssl->state = 0x16;
                                    }
                                    goto stateDone;
                                }
                            }
                        }
                    } else if (s == 0x19) {
                        if (type == 0x14) {
                            ssl->state = ProtoSSLActivateReadCipher(ssl);
                            buf->recvProcessed = buf->recvLength;
                        }
                        goto stateDone;
                    } else if (s == 0x1a) {
                        unsigned char* p = ProtoSSLFindHandshakeMessage(ssl, 0x14);
                        if (!p)
                            goto stateDone;
                        ns = ProtoSSLVerifyServerFinished(ssl, p);
                    } else {
                        goto stateDone;
                    }
                    ssl->state = ns;
                stateDone:;
                }
                if (buf->recvProcessed >= buf->recvLength) {
                    buf->recvProcessed = 0;
                    buf->recvLength = 0;
                    buf->recvDone = 0;
                }
            }
        } while (progress && ssl->sock);
    }
}

}
