struct Entry { int next; struct Node* node; int pad[4]; };
struct Node { int pad[4]; unsigned hash; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
// Finds an entry in a hash chain using its hash and pointer key.
// FUNCTION: 0x0099B870
unsigned __fastcall FUN_0099B870(Table** self, void*, Node*** key, unsigned index) {
    Table* table = *self;
    unsigned result = index;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && (entry->node->hash & table->mask) == index) {
        while ((entry->node->hash & table->mask) != index || entry->node != **key) {
            result = entry->next;
            if (result == -1) return -1;
            entry = &table->entries[result];
        }
        return result;
    }
    return -1;
}

