struct HKey { char pad[0x10]; unsigned hash; };
struct HEntry { int next; HKey* key; int pad[5]; };
struct HTable { int unk0; unsigned mask; HEntry entries[1]; };
struct HHolder { HTable* table; int FindIndex(HKey* const* k, int idx) const; };

// Finds the index of the hash-table entry in bucket idx whose key equals *k; -1 if none.
// FUNCTION: 0x009520E0
int HHolder::FindIndex(HKey* const* k, int idx) const
{
    HTable* t = table;
    int cur = idx;
    HEntry* e = &t->entries[cur];
    if (e->next != -2 && (int)(e->key->hash & t->mask) == idx) {
        for (;;) {
            if ((int)(e->key->hash & t->mask) == idx && e->key == *k)
                return cur;
            cur = e->next;
            if (cur == -1)
                return -1;
            e = &t->entries[cur];
        }
    }
    return -1;
}
