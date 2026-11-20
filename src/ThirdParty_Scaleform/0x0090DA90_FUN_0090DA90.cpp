#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
struct RefData { int unk0, unk4; volatile LONG unk8; };
struct RefPair { RefData* unk0; RefData* unk4; };
// Releases both reference-counted objects.
// FUNCTION: 0x0090DA90
void __fastcall FUN_0090DA90(RefPair* self) {
    RefData* p = self->unk4;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
    p = self->unk0;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
}
