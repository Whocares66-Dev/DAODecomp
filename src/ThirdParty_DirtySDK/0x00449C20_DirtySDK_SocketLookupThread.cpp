#define _WINSOCKAPI_
#include <windows.h>
struct hostent { char* name; char** aliases; short type; short length; char** h_addr_list; };
extern "C" hostent* __stdcall gethostbyname(const char*);
namespace FESL { void Free(void*, unsigned, unsigned); }
namespace DirtySDK {
struct SocketState { char pad[0x104c]; unsigned unk104C; };
struct Lookup { int status; unsigned address; char pad[8]; char name[0x44]; LONG owner; };
extern SocketState* g_socketState;
// FUNCTION: 0x00449C20
int SocketLookupThread(Lookup* lookup) {
    SocketState* state = g_socketState;
    hostent* host = gethostbyname(lookup->name);
    if (host) {
        unsigned char* p = (unsigned char*)host->h_addr_list[0];
        unsigned address = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
        lookup->address = address;
        lookup->status = 1;
    } else {
        lookup->status = -1;
    }
    if (InterlockedExchange(&lookup->owner, 1))
        FESL::Free(lookup, 0x64736f63, state->unk104C);
    return 0;
}
}


