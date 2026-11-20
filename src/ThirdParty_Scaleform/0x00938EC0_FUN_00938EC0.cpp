struct Key { int unk0; int unk4; int unk8; int unkC; unsigned hash; };
struct Buckets { int unk0; unsigned mask; };
struct FindResult { void* table; int index; };
struct Table {
    Buckets* buckets;
    int FUN_009350E0(Key** key, unsigned index);
    FindResult* FUN_00938760(FindResult* out, Key** key);
    // Finds a key; returns the table and index, or nulls.
    FindResult FUN_00938EC0(Key** key, bool flag);
};
// FUNCTION: 0x00938EC0
FindResult Table::FUN_00938EC0(Key** key, bool flag) {
    FindResult local;
    FindResult* p;
    if (flag) {
        if (buckets != 0) {
            int idx = FUN_009350E0(key, (*key)->hash & buckets->mask);
            if (idx >= 0) {
                local.table = this;
                local.index = idx;
                p = &local;
                goto done;
            }
        }
        local.table = 0;
        local.index = 0;
        p = &local;
    } else {
        p = FUN_00938760(&local, key);
    }
done:
    return *p;
}
