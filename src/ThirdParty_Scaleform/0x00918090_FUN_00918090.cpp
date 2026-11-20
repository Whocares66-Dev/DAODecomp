#include <string.h>
struct Entry { int next; int hash; char* value; };
struct Table { char pad[8]; Entry entries[1]; };
// Searches a chain for a matching string.
// FUNCTION: 0x00918090
int __fastcall FUN_00918090(Table** self, void*, char** key, int hash) {
    Table* table = *self;
    int index = hash;
    Entry* entry = &table->entries[index];
    if (entry->next == -2 || entry->hash != hash) return -1;
    do {
        if (entry->hash == hash && strcmp(entry->value + 12, *key + 12) == 0) return index;
        index = entry->next;
        if (index == -1) return -1;
        entry = &table->entries[index];
    } while (true);
}
