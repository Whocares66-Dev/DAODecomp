// Hash-set lookup: computes the key's hash on demand, finds its entry and returns the address of the entry's value, or 0.

struct HashKeyObj {
    int pad0[2];
    int flag8;        // +0x08: hash not yet computed when 0
    int pad1;
    unsigned hash;    // +0x10
    void FUN_009808A0();   // computes the hash (called with this = the key)
};

struct HashSetEntry {
    int pad0;
    void* value;      // +0x04
    int pad1[7];      // entries are 36 bytes
};

struct HashSetBlock {
    int pad0;
    __forceinline unsigned MaskHash(HashKeyObj** key) { return (*key)->hash & mask; }
    unsigned mask;    // +0x04
    int pad1;
};

struct HashSetT {
    HashSetBlock* table;  // +0x00
    int FUN_0099BAE0(void* const& key, unsigned hash);
    void* FUN_0099C900(HashKeyObj** key);
};

// FUNCTION: 0x0099C900
void* HashSetT::FUN_0099C900(HashKeyObj** key) {
    void* k;
    HashKeyObj* obj = *key;
    if ((obj->flag8 == 0) ? (k = key, true) : (k = key, false))
        obj->FUN_009808A0();
    HashSetBlock* blk = table;
    if (blk != 0) {
        int idx = FUN_0099BAE0(k, blk->MaskHash(key));
        if (idx >= 0) {
            HashSetEntry* e = (HashSetEntry*)((char*)table + 0xc) + idx;
            if (e != 0)
                return &e->value;
        }
    }
    return 0;
}
