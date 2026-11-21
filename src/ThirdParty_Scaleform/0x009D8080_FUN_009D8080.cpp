#include <intrin.h>
struct Entry { int next; unsigned hash; unsigned short value; };
struct Table { unsigned count, mask; Entry entries[1]; };
class HashTable {
public:
 Table* table;
 void FUN_009D8570(unsigned);
 void FUN_009D8080(const unsigned short*, unsigned);
};
// Inserts a two-byte value into a chained hash table.
// FUNCTION: 0x009D8080
void HashTable::FUN_009D8080(const unsigned short* value, unsigned hash) {
 if (!table) FUN_009D8570(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_009D8570(table->mask * 2 + 2);
 Table* header = table; unsigned index = (volatile unsigned&)hash; index &= header->mask; _WriteBarrier();
 ++header->count;
 Table* t = table;
 Entry* entry = &t->entries[index];
 int next = entry->next;
 if (next == -2) { entry->next = -1; entry->value = *value; entry->hash = index; return; }
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
 Entry* freeEntry = &t->entries[freeIndex];
 if (entry->hash == index) {
  if (freeEntry) { freeEntry->next = next; freeEntry->hash = entry->hash; freeEntry->value = entry->value; }
  entry->value = *value; entry->next = freeIndex; entry->hash = index;
 } else {
  Entry* prev = &t->entries[entry->hash];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (freeEntry) { freeEntry->next = next; freeEntry->hash = entry->hash; freeEntry->value = entry->value; }
  prev->next = freeIndex; entry->value = *value; entry->next = -1; entry->hash = index;
 }
}

