#pragma once
// DirtySDK ProtoSSL: the TLS client/server layer used by ProtoAries and
// ProtoHttp. All __cdecl. Read from the exe; the signatures were read from the
// instructions and the call sites (parameter names are descriptive). Functions
// that take values in registers (custom register conventions) cannot be declared
// in C++; they are listed at the end.

struct sockaddr_in;

namespace DirtySDK
{

struct ProtoSSLRef;
struct ProtoSSLCert;

unsigned int __cdecl ProtoSSLProcessRecord(ProtoSSLRef *ref);      // 0x0044C6E0
int __cdecl ProtoSSLFindOid(const unsigned char *oid, int length); // 0x0044CCB0
int __cdecl ProtoSSLParseCertificate(ProtoSSLRef *ssl, ProtoSSLCert *cert, unsigned char *der,
                                     int length);                                                          // 0x0044CD90
ProtoSSLRef *__cdecl ProtoSSLCreate();                                                                     // 0x0044DB90
void __cdecl ProtoSSLDestroy(ProtoSSLRef *ref);                                                            // 0x0044DBD0
ProtoSSLRef *__cdecl ProtoSSLAccept(ProtoSSLRef *listener, int secure, sockaddr_in *address, int *length); // 0x0044DC00
int __cdecl ProtoSSLConnect(ProtoSSLRef *ref, int secure, const char *host, unsigned int address,
                            int port);                       // 0x0044DC80
int __cdecl ProtoSSLDisconnect(ProtoSSLRef *ref);            // 0x0044DE00; reads its argument at [esp+4]; calls
                                                             // ProtoSSLReset (register convention) and returns 0
int __cdecl ProtoSSLSendClientHello(ProtoSSLRef *ref);       // 0x0044DE20
int __cdecl ProtoSSLSendClientKeyExchange(ProtoSSLRef *ref); // 0x0044DFC0
int __cdecl ProtoSSLSendFinished(ProtoSSLRef *ref);          // 0x0044E2D0
void __cdecl ProtoSSLUpdate(ProtoSSLRef *ref);               // 0x0044E780
int __cdecl ProtoSSLSend(ProtoSSLRef *ref, const char *buffer,
                         int length); // 0x0044EB60
int __cdecl ProtoSSLRecv(ProtoSSLRef *ref, char *buffer,
                         int length); // 0x0044EC00
int __cdecl ProtoSSLStat(ProtoSSLRef *ref, int select, void *buffer,
                         int length); // 0x0044ECE0

// Register-convention functions (arguments in registers, set by their callers;
// not declarable):
//   0x0044C280 ProtoSSLMixRandom (edi,ebx)
//   0x0044C2F0 ProtoSSLReset (eax,ebx)
//   0x0044C420 ProtoSSLBuildRecord (eax,edx)
//   0x0044CB80 ProtoSSLFindHandshakeMessage (eax)
//   0x0044CBD0 ProtoSSLRsaRecoverDigest (eax,ecx)
//   0x0044CC40 ProtoSSLAsn1ReadLength (ecx)
//   0x0044DED0 ProtoSSLParseServerHello (ecx)
//   0x0044DF50 ProtoSSLHandleCertificate (eax,esi)
//   0x0044E280 ProtoSSLActivateWriteCipher (edi)
//   0x0044E4A0 ProtoSSLActivateReadCipher (eax)
//   0x0044E4D0 ProtoSSLVerifyServerFinished (eax)

} // namespace DirtySDK
