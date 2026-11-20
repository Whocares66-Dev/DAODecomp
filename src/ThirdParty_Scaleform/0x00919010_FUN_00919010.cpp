struct HashText {
    unsigned hash;
    int unk4;
    int unk8;
    unsigned char text[1];
};
struct HashEntry { HashText* value; };
struct HashKey { HashEntry* entry; };
struct Result { void* owner; int index; };
struct HashTable {
    struct Data { unsigned unk0; unsigned mask; };
    Data* unk0;

    int FUN_00918A20(HashKey*, unsigned);
    Result* FUN_00919010(Result*, HashKey*);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
__forceinline unsigned Hash(const unsigned char* text, unsigned length) { return FUN_0090F100(text, length, 0x1505); }
// Finds a key in the table and returns its owner and index when present.
// FUNCTION: 0x00919010
Result* HashTable::FUN_00919010(Result* result, HashKey* key) {
    if (unk0 != 0) {
        unsigned hash = Hash(key->entry->value->text, key->entry->value->hash & 0x7fffffff);
        unsigned mask = unk0->mask;
        mask &= hash;
        int index = FUN_00918A20(key, mask);
        if (index >= 0) {
            result->owner = this;
            result->index = index;
            return result;
        }
    }
    result->owner = 0;
    result->index = 0;
    return result;
}





