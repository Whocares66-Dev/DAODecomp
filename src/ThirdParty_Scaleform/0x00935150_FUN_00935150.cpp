struct Node {
    const char* text;
    void* manager;
    Node* lowercase;
    int refs;
    unsigned hash;
    void FUN_009808A0();
};

struct StringRef {
    Node* node;
    __forceinline bool equals(const StringRef& other) const {
        if (!other.node->lowercase)
            other.node->FUN_009808A0();
        return node->lowercase == other.node->lowercase;
    }
};

struct Entry { int next; StringRef key; int unk8, unkC, unk10;
    __forceinline bool matches(const StringRef* s) const { return s->equals(key); }
};
struct Table { int unk0; unsigned mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    int FUN_00935150(const StringRef* const& key, unsigned index);
};
// Searches a chain for the key's value and returns its index.
// FUNCTION: 0x00935150
int HashTable::FUN_00935150(const StringRef* const& key, unsigned index) {
    Table* t = table;
    Entry* e = &t->entries[index];
    unsigned current = index;
    if (e->next == -2 || (e->key.node->hash & t->mask) != index) return -1;
    do {
        if ((t->mask & e->key.node->hash) == index) {
            if (e->matches(key)) return current;
        }
        current = e->next;
        if (current == -1) return -1;
        t = table;
        e = &t->entries[current];
    } while (true);
}
