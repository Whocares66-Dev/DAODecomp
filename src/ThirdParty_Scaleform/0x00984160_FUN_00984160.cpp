#include <string.h>
struct EntryValue { const char* text; int pad[3]; unsigned hash; };
struct Entry { int next; EntryValue* value; int pad[4]; };
struct TableData { int pad; unsigned mask; Entry entries[1]; };
struct Table { TableData* data; unsigned FUN_00984160(const char**, unsigned); };
// Finds an entry in a hash chain by its string key.
// FUNCTION: 0x00984160
unsigned Table::FUN_00984160(const char** key, unsigned index) {
    TableData* table = data;
    unsigned result = index;
    Entry* entry = &table->entries[result];
    if (entry->next == -2 || (entry->value->hash & table->mask) != index) return -1;
    do {
        if ((entry->value->hash & table->mask) == index && strcmp(entry->value->text, *key) == 0) return result;
        result = entry->next;
        if (result == -1) return -1;
        entry = &table->entries[result];
    } while (true);
}

