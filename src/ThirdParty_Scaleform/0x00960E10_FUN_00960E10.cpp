struct HEntry { int next; unsigned short key; unsigned short pad; };
struct HTable { int unk0; unsigned mask; HEntry e[1]; };

struct HashIndex {
    HTable* t;
    unsigned FUN_00960E10(const unsigned short* k, unsigned idx);
};

// Looks up key *k in a chained hash table, starting at bucket idx; returns entry index or -1.
// FUNCTION: 0x00960E10
unsigned HashIndex::FUN_00960E10(const unsigned short* k, unsigned idx)
{
    HTable* tb = t;
    HEntry* e = &tb->e[idx];
    unsigned r = idx;
    if (e->next != -2 && (e->key & tb->mask) == idx) {
        for (;;) {
            if ((e->key & tb->mask) == idx && e->key == *k)
                return r;
            r = e->next;
            if (r == 0xffffffff)
                return 0xffffffff;
            e = &tb->e[r];
        }
    }
    return 0xffffffff;
}
