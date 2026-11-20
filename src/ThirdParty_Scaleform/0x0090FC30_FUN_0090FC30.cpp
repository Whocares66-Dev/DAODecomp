#include <windows.h>

struct RefData { int unk0; int unk4; LONG unk8; };
extern RefData DAT_00C16D9C;
extern LONG DAT_00C16DA4;
namespace GMemory { void __stdcall Free(void* ptr); }

// Releases the current reference and replaces it with the shared empty value.
// FUNCTION: 0x0090FC30
void __fastcall FUN_0090FC30(RefData** self)
{
    InterlockedExchangeAdd(&DAT_00C16DA4, 1);
    RefData* old = *self;
    LONG count = InterlockedExchangeAdd(&old->unk8, -1);
    if (--count == 0)
        GMemory::Free(old);
    *self = &DAT_00C16D9C;
}

