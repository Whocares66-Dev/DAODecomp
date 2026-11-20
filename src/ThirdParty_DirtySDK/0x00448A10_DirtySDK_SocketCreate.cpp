#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
extern "C" int __stdcall WSAStartup(unsigned short, void *);
namespace FESL { void *Alloc(unsigned, int, int); }
namespace DirtySDK {
struct NetCrit { int data[11]; };
struct SocketState { char pad[0x104c]; int group; int version; int unk1054; HANDLE thread; int unk105c; HANDLE volatile event; NetCrit crit; };
extern SocketState *g_socketState;
int DirtyMemGroupQuery();
void NetLibCreate(int);
void NetIdleAdd(void (*)(void *), void *);
void SocketIdle(void *);
DWORD WINAPI SocketRecvThread(void *);
void NetCritInit(NetCrit *, char *);
// FUNCTION: 0x00448A10
unsigned SocketCreate(int priority) {
    SocketState *state = g_socketState;
    int group = DirtyMemGroupQuery();
    if (state) return -1;
    state = (SocketState *)FESL::Alloc(0x1090, 'dsoc', group);
    if (!state) return -2;
    memset(state, 0, 0x1090);
    state->group = group;
    g_socketState = state;
    NetLibCreate(priority);
    NetIdleAdd(SocketIdle, state);
    struct { unsigned short version; unsigned short rest; int padding[99]; } data;
    memset(&data, 0, 400);
    WSAStartup(2, &data);
    state->version = (unsigned char)(data.version >> 8) | ((unsigned char)data.version << 8);
    state->event = CreateEventA(0, 0, 0, 0);
    NetCritInit(&state->crit, "recv-event-crit");
    DWORD threadId;
    state->thread = (HANDLE)1;
    HANDLE thread = CreateThread(0, 0, SocketRecvThread, 0, 0, &threadId);
    state->thread = thread;
    if (thread) {
        SetThreadPriority(*(volatile HANDLE *)&state->thread, priority);
        CloseHandle(*(volatile HANDLE *)&state->thread);
    }
    return 0;
}
}



