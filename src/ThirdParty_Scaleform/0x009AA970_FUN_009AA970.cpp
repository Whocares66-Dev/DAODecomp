#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Ref {
    int unk0;
    int unk4;
    LONG unk8;
};

struct Entry {
    int unk0;
    int unk4;
    Ref* unk8;
    int unkC;
    int unk10;
};

struct Table {
    int unk0;
    unsigned mask;
    Entry entries[1];
};

// Releases the reference in each occupied entry, then frees the table.
// FUNCTION: 0x009AA970
void __fastcall FUN_009AA970(Table** table)
{
    if (*table) {
        unsigned mask = (*table)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*table)->entries[i];
            if (entry->unk0 != -2) {
                Ref* ref = entry->unk8;
                if (InterlockedExchangeAdd(&ref->unk8, -1) - 1 == 0)
                    GMemory::Free(ref);
                entry->unk0 = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}
