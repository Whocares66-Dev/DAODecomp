struct NodeValue { int pad[4]; unsigned hash; };
struct Entry { int next; NodeValue* value; int pad[3]; };
struct Table { int pad; unsigned mask; Entry entries[1]; };
struct HashTable { Table* table; unsigned FUN_009350E0(NodeValue** key, unsigned index); };
// Searches a hash chain for the supplied value pointer.
// FUNCTION: 0x009350E0
unsigned HashTable::FUN_009350E0(NodeValue** key, unsigned index) {
    Table* t = table;
    unsigned current = index;
    Entry* e = &t->entries[index];
    if (e->next != -2 && (e->value->hash & t->mask) == index) {
        while ((e->value->hash & t->mask) != index || e->value != *key) {
            current = e->next;
            if (current == (unsigned)-1) return -1;
            e = &t->entries[current];
        }
        return current;
    }
    return -1;
}
