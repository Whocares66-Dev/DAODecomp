struct EntryValue { int pad[4]; unsigned hash; };
struct Entry { int next; EntryValue* value; int unk8; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
// Finds a matching value in a hash table chain.
// FUNCTION: 0x00952020
int __fastcall FUN_00952020(Table** self, void*, EntryValue*** key, unsigned index)
{
    Table* table = *self;
    unsigned result = index;
    Entry* entry = &table->entries[result];
    if (entry->next != -2 && (entry->value->hash & table->mask) == index) {
        while ((entry->value->hash & table->mask) != index || entry->value != **key) {
            result = entry->next;
            if (result == -1) return -1;
            entry = &table->entries[result];
        }
        return result;
    }
    return -1;
}
