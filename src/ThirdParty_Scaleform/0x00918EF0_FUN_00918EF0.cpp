#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Ref {
    int unk0;
    int unk4;
    LONG refs;
};

struct Entry {
    int next;
    Ref* value;
    int unk8;
};

struct Table {
    unsigned unk0;
    unsigned mask;
    Entry entries[1];
};

// Releases the references in occupied slots, then frees and clears the table.
// FUNCTION: 0x00918EF0
void __fastcall FUN_00918EF0(Table** table)
{
    if (*table) {
        unsigned mask = (*table)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*table)->entries[i];
            if (entry->next != -2) {
                Ref* ref = entry->value;
                if (InterlockedExchangeAdd(&ref->refs, -1) - 1 == 0)
                    GMemory::Free(ref);
                entry->next = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}
