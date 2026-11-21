struct HNode { int pad[4]; unsigned hash; };
struct HTable { int unk0; unsigned mask; };
struct HashSet;
struct FindResult { HashSet* table; int index; };
struct HashSet {
    HTable* table;
    unsigned FindIndex(HNode* const* key, unsigned index);
    FindResult* FUN_00938700(FindResult* out, HNode** key);
    FindResult FUN_00938E40(HNode** key, bool flag);
};
// Finds a key directly or through the alternate lookup path.
// FUNCTION: 0x00938E40
FindResult HashSet::FUN_00938E40(HNode** key, bool flag) {
    FindResult local;
    FindResult* p;
    if (flag) {
        if (table != 0) {
            int idx = FindIndex(key, (*key)->hash & table->mask);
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
        p = FUN_00938700(&local, key);
    }
done:
    return *p;
}
