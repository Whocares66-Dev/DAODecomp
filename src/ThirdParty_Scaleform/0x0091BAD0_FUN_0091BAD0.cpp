struct RCPtr { void Assign(const RCPtr&); };
struct Entry { int value; RCPtr ptr; int unk8; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct Pair { int* key; RCPtr* value; };
struct HashTable {
    Table* table;
    int FUN_00936560(Pair*, unsigned);
    void FUN_0091AF70(Pair*, unsigned);
    void FUN_0091BAD0(Pair*);
};
__forceinline unsigned HashKey(int* key) { unsigned i = 4; unsigned hash = 0x1505; do { hash = hash * 0x1003f + ((unsigned char*)key)[--i]; } while (i > 0); return hash; }
// Hashes the four-byte key and updates or inserts its associated value.
// FUNCTION: 0x0091BAD0
void HashTable::FUN_0091BAD0(Pair* pair) {
    unsigned char* key = (unsigned char*)pair->key;
    unsigned hash = HashKey(pair->key);
    Table* t = table;
    if (t) {
        int index = FUN_00936560(pair, t->mask & hash);
        if (index >= 0) {
            Entry* entry = (Entry*)t + index + 1;
            entry->value = *(int*)key;
            entry->ptr.Assign(*pair->value);
            return;
        }
    }
    FUN_0091AF70(pair, hash);
}




