#include <windows.h>
namespace FESL { void Free(void*, int, int); }
namespace DirtySDK {
struct SocketState { char pad0[0x104c]; int unk104C; };
struct Lookup { char pad0[0x54]; LONG unk54; };
extern SocketState* g_socketState;
// FUNCTION: 0x00449BE0
void SocketLookupFree(Lookup* lookup) {
    SocketState* state = g_socketState;
    if (InterlockedExchange(&lookup->unk54, 1))
        FESL::Free(lookup, 0x64736f63, state->unk104C);
}
}
