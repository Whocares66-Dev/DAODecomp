struct Entry { unsigned next, hash, unk8, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
static struct {
    Table* table;
    // Finds a matching hash in the indexed chain.
    // FUNCTION: 0x00935BE0
    __declspec(noinline) unsigned FUN_00935BE0(unsigned* key, unsigned index) {
        unsigned result = index;
        Table* t = table;
        Entry* entry = &t->entries[index];
        if (entry->next != -2 && (entry->hash & t->mask) == index) {
            unsigned mask = t->mask;
            while ((entry->hash & mask) != index || entry->hash != *key) {
                result = entry->next;
                if (result == -1) return -1;
                entry = &t->entries[result];
            }
            return result;
        }
        return -1;
    }
} object;
unsigned use(unsigned* key, unsigned index) { return object.FUN_00935BE0(key,index); }
