#include <string.h>
struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct Entry { int next; StringData* str; int unk8; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned hash(unsigned mask, StringData* const& s) { unsigned len = s->length & 0x7fffffff; const unsigned char* text = s->text; return FUN_0090F100(text, len, 0x1505) & mask; }
struct HashTable { Table* table; unsigned FUN_009247B0(StringData** key, unsigned index); };
// Finds a matching string in a hash bucket chain.
// FUNCTION: 0x009247B0
unsigned HashTable::FUN_009247B0(StringData** key, unsigned index) {
    const unsigned bucket = index;
    unsigned current = index;
    Entry* entry = &table->entries[index];
    if (entry->next == -2 || hash(table->mask, entry->str) != bucket) return -1;
    do {
        if (hash(table->mask, entry->str) == bucket && strcmp((char*)entry->str->text, (char*)(*key)->text) == 0) return current;
        current = entry->next;
        if (current == -1) return -1;
        entry = &table->entries[current];
    } while (true);
}
