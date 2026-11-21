#include <string.h>
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct StringData { unsigned length; unsigned unk4, unk8; unsigned char text[1]; };
struct Entry { unsigned next; StringData* key; unsigned unk8, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
struct HashTable { Table* table; unsigned FUN_009BB150(StringData** key, unsigned index); };
// Searches a hash chain for a matching string.
// FUNCTION: 0x009BB150
unsigned HashTable::FUN_009BB150(StringData** key, unsigned index) {
    unsigned current = index;
    Table* t = table;
    Entry* entry = &t->entries[index];
    if (entry->next != 0xfffffffe) {
        unsigned mask = t->mask; unsigned len = entry->key->length; const unsigned char* text = entry->key->text;
        if ((FUN_0090F100(text, len & 0x7fffffff, 0x1505) & mask) == index) {
            do {
                unsigned mask = table->mask; unsigned len2 = entry->key->length; const unsigned char* text2 = entry->key->text;
                if ((FUN_0090F100(text2, len2 & 0x7fffffff, 0x1505) & mask) == index && strcmp((const char*)entry->key->text, (const char*)(*key)->text) == 0)
                    return current;
                current = entry->next;
                if (current == 0xffffffff) return 0xffffffff;
                entry = &table->entries[current];
            } while (true);
        }
    }
    return 0xffffffff;
}
