struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual bool Match(unsigned a);
};
struct Entry {
    unsigned next;
    unsigned key;
    Obj* obj;
    unsigned extra;
    unsigned pad;
};
struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};
struct Key { unsigned key; unsigned arg; };

struct Holder {
    Table* t;
    // Looks up a key in a chained hash table, returns entry index or -1.
    int FUN_009798A0(const Key* k, unsigned idx) const;
};

// FUNCTION: 0x009798A0
int Holder::FUN_009798A0(const Key* k, unsigned idx) const
{
    const Entry* e = &t->entries[idx];
    unsigned i = idx;
    if (e->next != 0xFFFFFFFE && ((((e->key >> 6) ^ e->extra) ^ e->key) & t->mask) == idx) {
        for (;;) {
            if (((((e->key >> 6) ^ e->extra) ^ e->key) & t->mask) == idx && e->key == k->key) {
                if (e->obj->Match(k->arg))
                    return i;
            }
            i = e->next;
            if (i == 0xFFFFFFFF)
                break;
            e = &t->entries[i];
        }
    }
    return -1;
}
