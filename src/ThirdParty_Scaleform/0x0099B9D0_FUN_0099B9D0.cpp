struct EntryValue { char pad[16]; unsigned hash; };
struct Entry { int next; EntryValue* value; char pad[28]; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
static struct {
    Table* table;
    // Searches the chain for a matching value pointer.
    // FUNCTION: 0x0099B9D0
    unsigned FUN_0099B9D0(EntryValue** value, unsigned index)
    {
        Table* table = this->table;
        unsigned current = index;
        Entry* entry = &table->entries[index];
        if (entry->next != -2 && (entry->value->hash & table->mask) == index) {
            while ((entry->value->hash & table->mask) != index || entry->value != *value) {
                current = entry->next;
                if (current == -1) return -1;
                entry = &table->entries[current];
            }
            return current;
        }
        return -1;
    }
} instance;
unsigned force(EntryValue** value, unsigned index) { return instance.FUN_0099B9D0(value, index); }
