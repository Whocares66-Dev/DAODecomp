#include <string.h>
#include "DirtySDK/Socket.h"

typedef unsigned int SOCKET;
typedef void* HANDLE;

struct sockaddr {
    unsigned short sa_family;
    unsigned short sa_port;
    unsigned int sa_addr;
    unsigned int sa_zero1;
    unsigned int sa_zero2;
};

extern "C" {
int __stdcall connect(SOCKET, const sockaddr*, int);
int __stdcall WSAGetLastError(void);
int __stdcall WSASetEvent(HANDLE);
}

namespace DirtySDK {

struct SocketAddrMapEntry {
    unsigned int addr;
    unsigned int mask;
    unsigned int remap;
    unsigned int service;
    unsigned short srcPort;
    unsigned short dstPort;
};

struct SocketNameMapEntry {
    char dnsName[0x60];
    unsigned int remap;
    unsigned int unk64;
    unsigned int unk68;
};

struct SocketRec {
    SocketRec* next;
    SocketRec* closedNext;
    int family;
    int type;
    int protocol;
    char opened;
    char pad15[3];
    SOCKET sock;
};

struct SocketState {
    SocketRec* head;
    SocketRec* closed;
    SocketAddrMapEntry addrMap[32];
    SocketNameMapEntry nameMap[32];
    char pad1008[0x1060 - 0x1008];
    HANDLE event;
};

extern SocketState* g_socketState;

static int SocketWildcardMatch(const char* pattern, const char* name) {
    if (*pattern == '\0') return 0;
    const char* patEnd = pattern + strlen(pattern) - 1;
    if (*pattern == '*') {
        const char* nameEnd = name + strlen(name) - 1;
        while (nameEnd != name && patEnd != pattern && *nameEnd == *patEnd) {
            nameEnd--;
            patEnd--;
        }
        if (*patEnd == '*') {
            nameEnd++;
            patEnd++;
        }
        return strcmp(nameEnd, patEnd) == 0;
    }
    if (*patEnd == '*') {
        const char* p = pattern;
        const char* n = name;
        while (*n != '\0' && *p != '\0' && *n == *p) {
            n++;
            p++;
        }
        return *p == '*';
    }
    return strcmp(name, pattern) == 0;
}

static SocketNameMapEntry* SocketFindNameMapEntry(SocketState* state, const char* name) {
    unsigned int i;
    SocketNameMapEntry* found;
    for (i = 0, found = 0; i < 32; ++i) {
        if (SocketWildcardMatch(state->nameMap[i].dnsName, name)) {
            found = &state->nameMap[i];
            break;
        }
    }
    return found;
}

// FUNCTION: 0x00448310
static const sockaddr* SocketTranslateAddress(const sockaddr* name, sockaddr* temp) {
    SocketState* state = g_socketState;
    const unsigned char* bytes = (const unsigned char*)name;
    unsigned int addr = (((((unsigned int)bytes[4] << 8) | bytes[5]) << 8) | bytes[6]) << 8 | bytes[7];
    unsigned int port = ((unsigned int)bytes[2] << 8) | bytes[3];
    int buf[4];
    SocketFormatDottedQuad(bytes, (char*)buf, 16);
    SocketNameMapEntry* nameEntry = SocketFindNameMapEntry(state, (const char*)buf);
    if (nameEntry != 0 && nameEntry->remap != 0) {
        addr = nameEntry->remap;
    }
    for (unsigned int i = 0; i < 32; ++i) {
        SocketAddrMapEntry* e = &state->addrMap[i];
        if (e->remap != 0 && e->addr == ((volatile unsigned int&)addr & e->mask) && (e->srcPort == 0 || port == 0 || e->srcPort == port)) {
            unsigned int dstPort = e->dstPort ? e->dstPort : port;
            *temp = *name;
            unsigned char* out = (unsigned char*)temp;
            unsigned int v = e->remap;
            out[7] = (unsigned char)v; v >>= 8;
            out[6] = (unsigned char)v; v >>= 8;
            out[5] = (unsigned char)v; v >>= 8;
            out[4] = (unsigned char)v;
            out[2] = (unsigned char)(dstPort >> 8);
            out[3] = (unsigned char)dstPort;
            v = e->service;
            out[11] = (unsigned char)v; v >>= 8;
            out[10] = (unsigned char)v; v >>= 8;
            out[9] = (unsigned char)v; v >>= 8;
            out[8] = (unsigned char)v;
            return temp;
        }
    }
    return name;
}

static int SocketTranslateError(int result, int err) {
    if (result < 0) {
        if (err == 0x2733 || err == 0x3e5) {
            result = 0;
        } else if (err == 0x2743 || err == 0x2751) {
            result = -5;
        } else if (err == 0x2749) {
            result = -2;
        } else if (err == 0x274d) {
            result = -6;
        } else if (err == 0x2726) {
            result = -11;
        } else if (err == 0x2746) {
            result = -13;
        } else {
            result = -7;
        }
    }
    return result;
}

int SocketConnect(SocketRec* sock, const sockaddr* name, int nameLength) {
    SocketState* state = g_socketState;
    sock->opened = 0;
    sockaddr local;
    local.sa_family = 2;
    local.sa_port = 0;
    local.sa_addr = 0;
    local.sa_zero1 = 0;
    local.sa_zero2 = 0;
    int err = SocketBind(sock, &local, sizeof(local));
    if (err < 0 && err != -11) {
        return err;
    }
    int res = connect(sock->sock, SocketTranslateAddress(name, &local), nameLength);
    err = SocketTranslateError(res, WSAGetLastError());
    if (err == 0 && (sock->type == 2 || sock->type == 3)) {
        WSASetEvent(state->event);
    }
    return err;
}

}
