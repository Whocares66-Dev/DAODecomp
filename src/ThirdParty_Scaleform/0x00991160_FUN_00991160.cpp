#include <windows.h>
namespace GMemory { void __stdcall Free(void* ptr); }
struct RefBlock { int unk0; int unk4; LONG unk8; };
struct RefHolder { int unk0; RefBlock* unk4; };
// Decrements the referenced block's count and frees it when it reaches zero.
// FUNCTION: 0x00991160
void __fastcall FUN_00991160(RefHolder* self) {
    RefBlock* block = self->unk4;
    if (InterlockedExchangeAdd(&block->unk8, -1) - 1 == 0)
        GMemory::Free(block);
}

