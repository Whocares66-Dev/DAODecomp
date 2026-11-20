#include <string.h>
typedef unsigned int SOCKET;
typedef unsigned long u_long;
typedef void* HANDLE;
#define INVALID_SOCKET (SOCKET)(~0)
#define FIONBIO 0x8004667e
extern "C" {
SOCKET __stdcall socket(int, int, int);
int __stdcall ioctlsocket(SOCKET, long, u_long*);
int __stdcall setsockopt(SOCKET, int, int, const char*, int);
HANDLE __stdcall WSACreateEvent(void);
}
#define SOL_SOCKET 0xffff
#define SO_BROADCAST 0x20
namespace FESL { void* Alloc(unsigned size, int tag, int group); }
namespace DirtySDK {
struct NetCrit;
struct SocketRec {
    SocketRec* next;
    int unk4;
    int family;
    int type;
    int protocol;
    int unk14;
    SOCKET sock;
    char pad1C[0x54 - 0x1C];
    union {
        void* zeros[5];
        struct { void *unk54, *unk58, *unk5C, *unk60; HANDLE event; };
    };
    char crit[0x5A0 - 0x68];
};
struct SocketState {
    SocketRec* head;
    char pad[0x104c - 4];
    int memGroup;
};
extern SocketState* g_socketState;
void NetCritInit(NetCrit* crit, char* name);
void NetCritEnter(NetCrit*);
void NetCritLeave(NetCrit*);
// FUNCTION: 0x00448B40
SocketRec* SocketOpen(int family, int type, int protocol) {
    SocketState* state = g_socketState;
    SocketRec* rec;
    u_long arg = 1;
    SOCKET s = socket(family, type, protocol);
    if (s == INVALID_SOCKET) return 0;
    rec = (SocketRec*)FESL::Alloc(sizeof(SocketRec), 0x64736f63, state->memGroup);
    memset(rec, 0, sizeof(SocketRec));
    rec->sock = s;
    ioctlsocket(s, FIONBIO, &arg);
    if (type == 2) setsockopt(s, SOL_SOCKET, SO_BROADCAST, (char*)&arg, 4);
    rec->family = family;
    rec->type = type;
    rec->protocol = protocol;
    memset(rec->zeros, 0, sizeof(rec->zeros));
    rec->event = WSACreateEvent();
    NetCritInit((NetCrit*)rec->crit, "recvthread");
    NetCritEnter(0);
    rec->next = state->head;
    state->head = rec;
    NetCritLeave(0);
    return rec;
}
}


