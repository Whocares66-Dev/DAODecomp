struct Entry { unsigned next, hash, value; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
// Finds a matching hash in a chained table bucket.
// FUNCTION: 0x00991B20
unsigned __fastcall FUN_00991B20(Table** self, void*, unsigned* key, unsigned index) {
    Table* table = *self;
    unsigned result = index;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && (((volatile Entry*)entry)->hash & table->mask) == index) {
        while ((entry->hash & table->mask) != index || entry->hash != *key) {
            result = entry->next;
            if (result == -1) return -1;
            entry = &table->entries[result];
        }
        return result;
    }
    return -1;
}
