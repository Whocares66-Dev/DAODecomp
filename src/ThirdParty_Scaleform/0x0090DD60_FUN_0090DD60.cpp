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
    int state;
    Ref* first;
    Ref* second;
    int unkC;
    int unk10;
};

struct Table {
    int unk0;
    unsigned sizeMask;
    Entry entries[1];
};

class GFxFontMapData {
public:
    Table* table;
    void FUN_0090DD60() throw();
};

// Releases both references in every occupied font-map entry, then frees the table.
// FUNCTION: 0x0090DD60
void GFxFontMapData::FUN_0090DD60() throw() {
    if (table) {
        const unsigned sizeMask = table->sizeMask;
        for (unsigned i = 0; i <= sizeMask; ++i) {
            Entry* entry = &table->entries[i];
            if (entry->state != -2) {
                Ref* p = entry->second;
                if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
                    GMemory::Free(p);
                p = entry->first;
                if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
                    GMemory::Free(p);
                entry->state = -2;
            }
        }
        GMemory::Free(table);
        table = 0;
    }
}

