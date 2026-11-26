struct Pair8 {
    unsigned key;
    void* value;
};

struct InsertResult {
    void* node;
    void** bucket;
    bool inserted;
};

struct BoolTag {
    bool value;
};

struct FeslHashEntry {
    int pad[2];
    unsigned key;
};

struct FeslHashTable {
    InsertResult FUN_0042E620(const Pair8* pair, BoolTag tag);
};

struct FeslHashOwner {
    int unk00;
    FeslHashTable table;
    void FUN_0042EFB0(unsigned key, FeslHashEntry* entry);
};

// Inserts a key/entry pair into the hash table at +0x4 and records the key at entry+0x8.
// FUNCTION: 0x0042EFB0
void FeslHashOwner::FUN_0042EFB0(unsigned key, FeslHashEntry* entry) {
    Pair8 pair;
    pair.key = key;
    pair.value = entry;
    BoolTag tag;
    tag.value = false;
    table.FUN_0042E620(&pair, tag);
    entry->key = key;
}
