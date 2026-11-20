#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct CallbackTable { void* unk0; void (__fastcall *unk4)(void*, int); };
struct Callback { int unk0; int unk4; CallbackTable* unk8; };
struct RefData { int unk0; int unk4; volatile LONG unk8; };
struct State { int unk0; RefData* unk4; Callback* unk8; };
// Releases the callback and reference-counted storage, then marks the state invalid.
// FUNCTION: 0x00925120
void __fastcall FUN_00925120(State* state) {
    if (state->unk8) state->unk8->unk8->unk4(state->unk8, 0);
    RefData* data = state->unk4;
    if (InterlockedExchangeAdd(&data->unk8, -1) - 1 == 0) GMemory::Free(data);
    state->unk0 = -2;
}
