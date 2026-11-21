struct StringData {
    int pad0[2];
    int unk08;
    int unk0C;
    unsigned unk10;
};
struct StringRef { StringData* data; };
void __fastcall FUN_009808A0(int* self);
struct HashEntry { int unk00; void* value; int pad08[3]; };
struct HashBlock {
    int unk00;
    unsigned mask;
    int unk08;
    __forceinline unsigned MaskHash(const StringRef* key) { return key->data->unk10 & mask; }
};
struct HashTable {
    HashBlock* table;
    int FUN_00935150(const StringRef* const& key, unsigned index);
    void* FUN_009386A0(const StringRef* key);
};
// Looks up a string key and returns the corresponding value field.
// FUNCTION: 0x009386A0
void* HashTable::FUN_009386A0(const StringRef* key) {
    const StringRef* k;
    StringData* obj = key->data;
    if ((obj->unk08 == 0) ? (k = key, true) : (k = key, false))
        FUN_009808A0((int*)obj);
    HashBlock* blk = table;
    if (blk != 0) {
        int idx = FUN_00935150(k, blk->MaskHash(key));
        if (idx >= 0) {
            HashEntry* e = (HashEntry*)((char*)table + 0xc) + idx;
            if (e != 0)
                return &e->value;
        }
    }
    return 0;
}
