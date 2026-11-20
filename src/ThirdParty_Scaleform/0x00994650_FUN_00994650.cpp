struct Entry { unsigned next; int* hash; unsigned value; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
void __fastcall FUN_00924950(int* p);
struct HashTable {
    Table* table;
    int FUN_00991DE0(unsigned** key, unsigned index);
    void FUN_009944D0(unsigned** key, unsigned hash);
    void FUN_00994650(unsigned** key);
};
// Updates a hash entry and its reference-counted value, or inserts it.
// FUNCTION: 0x00994650
void HashTable::FUN_00994650(unsigned** key) {
    unsigned* hash = key[0];
    unsigned h = *hash;
    Table* t = table;
    if (t) {
        int index = FUN_00991DE0(key, t->mask & h);
        if (index >= 0) {
            Entry* e = (Entry*)((unsigned*)t + index * 3 + 3);
            e->next = *hash;
            int** value = (int**)key[1];
            if (*value) ++**value;
            if (e->hash) FUN_00924950(e->hash);
            e->hash = *value;
            return;
        }
    }
    FUN_009944D0(key, h);
}

