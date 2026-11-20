namespace GMemory { void __stdcall Free(void* ptr); }

struct HStr {
    void* data;
    void FUN_00924320(int a);
};

struct HEntry {
    int hash;
    int pad[4];
    HStr str;
    int pad2[2];
};

struct HTable {
    int size;
    unsigned mask;
    HEntry entries[1];
};

struct HashSet {
    HTable* table;
    // Clears the hash table: destroys every used entry, frees the table.
    void FUN_0097F2A0();
};

// FUNCTION: 0x0097F2A0
void HashSet::FUN_0097F2A0()
{
    if (table) {
        unsigned n = table->mask;
        for (unsigned i = 0; i <= n; i++) {
            HEntry* p = (HEntry*)((char*)table + 8 + i * 0x20);
            if (p->hash != -2) {
                p->str.FUN_00924320(0);
                if (p->str.data)
                    GMemory::Free(p->str.data);
                p->hash = -2;
            }
        }
        GMemory::Free(table);
        table = 0;
    }
}
