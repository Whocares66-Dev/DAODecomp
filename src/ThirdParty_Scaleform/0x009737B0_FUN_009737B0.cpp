// Hash table lookup: walks the collision chain from slot `index`, returns the slot of the matching key or -1.
struct HashKey {
    unsigned int a;
    unsigned int b;
    __forceinline bool operator==(const HashKey& o) const { return a == o.a && b == o.b; }
    __forceinline unsigned int Hash() const { return (a >> 6) ^ b ^ a; }
};

struct HashEntry {
    unsigned int next;
    HashKey key;
    unsigned int pad[4];
};

struct HashTable {
    unsigned int unk0;
    unsigned int mask;
    HashEntry entries[1];
    __forceinline HashEntry* At(unsigned int i) { return &entries[i]; }
};

struct HashOwner {
    HashTable* table;
    unsigned int FUN_009737B0(const HashKey* key, unsigned int index);
};

// FUNCTION: 0x009737B0
unsigned int HashOwner::FUN_009737B0(const HashKey* key, unsigned int index)
{
    unsigned int cur = index;
    HashTable* t = table;
    HashEntry* e = t->At(index);
    if (e->next != 0xFFFFFFFE && (e->key.Hash() & t->mask) == index) {
        for (;;) {
            if ((e->key.Hash() & t->mask) == index && e->key == *key)
                return cur;
            cur = e->next;
            if (cur == 0xFFFFFFFF)
                break;
            e = t->At(cur);
        }
    }
    return 0xFFFFFFFF;
}
