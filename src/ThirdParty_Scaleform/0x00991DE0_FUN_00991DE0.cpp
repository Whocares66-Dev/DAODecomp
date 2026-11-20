struct Entry { unsigned next, hash, value; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    unsigned FUN_00991DE0(unsigned** key, unsigned index);
};
// Finds a matching hash entry in a collision chain.
// FUNCTION: 0x00991DE0
unsigned HashTable::FUN_00991DE0(unsigned** key, unsigned index) {
    Table* t = table;
    unsigned result = index;
    Entry* e = &t->entries[result];
    if (e->next != -2 && (e->hash & t->mask) == index) {
        unsigned mask = t->mask;
        while ((e->hash & mask) != index || e->hash != **key) {
            result = e->next;
            if (result == -1) return -1;
            e = &t->entries[result];
        }
        return result;
    }
    return -1;
}
