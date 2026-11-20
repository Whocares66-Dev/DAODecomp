// Looks up a key in the table and returns the table and index when found.
struct Key { int unk0; int unk4; int unk8; int unkC; unsigned hash; void FUN_009808A0(); };
struct Buckets { int unk0; unsigned mask; };
struct FindResult { void* table; int index; };
struct Table {
    Buckets* buckets;
    int FUN_00935150(Key** volatile* keyRef, unsigned hash);
    FindResult FUN_00938760(Key** key);
};
// FUNCTION: 0x00938760
FindResult Table::FUN_00938760(Key** volatile key) {
    FindResult r;
    Key** k = key;
    Key* obj = *k;
    if (obj->unk8 == 0 ? (key = k, true) : (key = k, false)) {
        obj->FUN_009808A0();
    }
    Buckets* b = buckets;
    if (b != 0) {
        unsigned hash = (*k)->hash;
        hash &= b->mask;
        int idx = FUN_00935150(&key, hash);
        if (idx >= 0) {
            r.table = this;
            r.index = idx;
            return r;
        }
    }
    r.table = 0;
    r.index = 0;
    return r;
}
