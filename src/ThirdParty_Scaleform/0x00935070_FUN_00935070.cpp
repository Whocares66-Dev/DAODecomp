struct HNode { int pad[4]; unsigned hash; };
struct HEntry { int next; HNode* key; int pad[4]; };
struct HTable { int unk0; unsigned mask; HEntry entries[1]; };

struct HashSet {
    HTable* table;
    unsigned FindIndex(HNode* const* key, unsigned index);
};

// Looks up a key in a chained hash table; returns the entry index or -1.
// FUNCTION: 0x00935070
unsigned HashSet::FindIndex(HNode* const* key, unsigned index)
{
    HTable* t = table;
    unsigned r = index;
    HEntry* e = &t->entries[index];
    if (e->next != -2 && (e->key->hash & t->mask) == index) {
        while ((e->key->hash & t->mask) != index || e->key != *key) {
            r = e->next;
            if (r == (unsigned)-1)
                return (unsigned)-1;
            e = &t->entries[r];
        }
        return r;
    }
    return (unsigned)-1;
}
