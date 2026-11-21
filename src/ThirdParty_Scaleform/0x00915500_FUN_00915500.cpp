#include <intrin.h>
struct Value { int next; unsigned hash; void* data; void FUN_00914EF0(); Value* FUN_009869A0(const Value*); };
struct Table { int count; unsigned mask; Value entries[1]; };
struct Item { char pad[16]; unsigned key; };


struct HashTable { Table* table; void FUN_00915500(unsigned* key); };
// Removes the entry for a key from the table's collision chain.
// FUNCTION: 0x00915500
void HashTable::FUN_00915500(unsigned* key) {
    HashTable* volatile self = this;
    _ReadWriteBarrier();
    Table* table = this->table;

    if (table) {
        unsigned k = *key;

        unsigned index = table->mask & k;
        Value* entry = &table->entries[index];
        if (entry->next != -2 && entry->hash == index) {
            unsigned hash = index;
            unsigned prev = -1;
            while (entry->hash != hash || ((Item*)entry->data)->key != k) {
                prev = index;
                index = entry->next;
                if (index == -1) return;
                entry = &table->entries[index];
            }
            if (hash == index) {
                index = entry->next;
                if (index != -1) {
                    Value* replacement = &table->entries[index];
                    entry->FUN_00914EF0();
                    entry->FUN_009869A0(replacement);
                    entry = replacement;
                }
            } else {
                index = entry->next;
                table->entries[prev].next = index;
            }
            entry->FUN_00914EF0();
            --self->table->count;
        }
    }
}





