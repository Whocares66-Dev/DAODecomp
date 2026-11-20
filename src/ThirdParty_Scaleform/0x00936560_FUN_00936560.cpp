struct RCPtr {
    void* object;
};

struct Pair {
    int* key;
    RCPtr* value;
};

struct Entry {
    int next;
    int key;
    RCPtr value;

    __forceinline unsigned MaskedHash(unsigned mask) const
    {
        unsigned count = sizeof(key);
        unsigned hash = 0x1505;
        do {
            hash = hash * 0x1003f + ((const unsigned char*)&key)[--count];
        } while (count > 0);
        return hash & mask;
    }
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct HashTable {
    Table* table;
    int FUN_00936560(Pair* pair, unsigned bucket);
};

// Finds the index of a matching key in the bucket chain, or returns -1.
// FUNCTION: 0x00936560
int HashTable::FUN_00936560(Pair* pair, unsigned bucket)
{
    int cur = bucket;
    Table* d = table;
    Entry* p = &d->entries[bucket];
    const unsigned mask = d->mask;
    if (p->next != -2) {
        if (p->MaskedHash(mask) == bucket) {
            do {
                if (p->MaskedHash(mask) == bucket && p->key == *pair->key)
                    return cur;
                cur = p->next;
                if (cur == -1)
                    break;
                p = &d->entries[cur];
            } while (true);
        }
    }
    return -1;
}
