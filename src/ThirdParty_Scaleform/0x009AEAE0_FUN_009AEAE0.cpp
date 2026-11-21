#include <windows.h>
class GMemory { public: static void __stdcall Free(void*); };
struct Entry { int unk0; struct Ref* unk4; int unk8; int unkC; };
struct Ref { int unk0; int unk4; LONG unk8; };
struct Table { int unk0; int unk4; Entry entries[1]; };
// Releases occupied entries and their table.
// FUNCTION: 0x009AEAE0
void __fastcall FUN_009AEAE0(Table** table) {
    if (*table) {
        unsigned mask = (*table)->unk4;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &((Table*)*(Table**)table)->entries[i];
            if (entry->unk0 != -2) {
                Ref* ref = entry->unk4;
                if (InterlockedExchangeAdd(&ref->unk8, -1) - 1 == 0)
                    GMemory::Free(ref);
                entry->unk0 = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}




