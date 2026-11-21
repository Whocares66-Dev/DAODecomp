#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
struct Entry { int unk0; int unk4; struct Ref* unk8; };
struct Ref { int unk0; int unk4; LONG unk8; };
struct Table { int unk0; int unk4; Entry entries[1]; };
// Releases the entries and their table.
// FUNCTION: 0x00918BE0
void __fastcall FUN_00918BE0(Table** slot) {
    if (*slot) {
        unsigned mask = (*slot)->unk4;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*slot)->entries[i];
            if (entry->unk0 != -2) {
                Ref* ref = entry->unk8;
                if (InterlockedExchangeAdd(&ref->unk8, -1) - 1 == 0)
                    GMemory::Free(ref);
                entry->unk0 = -2;
            }
        }
        GMemory::Free(*slot);
        *slot = 0;
    }
}
