#include <intrin.h>
struct Key { unsigned a,b; };
__forceinline unsigned GetHash(const Key& key) { return (key.a >> 6) ^ key.b ^ key.a; }
struct Value { unsigned a,b,c,d; };
struct Input { Key* key; Value* value; };
struct Entry { unsigned next; Key key; Value value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable {
 Table* table;
 void FUN_009733C0(unsigned);
 void FUN_00974270(Input*, unsigned);
};
// Inserts a key and value into the hash table.
// FUNCTION: 0x00974270
void HashTable::FUN_00974270(Input* input, unsigned hash) {
 if (!table) FUN_009733C0(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_009733C0(table->mask * 2 + 2);
 hash &= table->mask;
 ++table->count;
 Table* t = table;
 Entry* entry = &t->entries[hash];
 if (entry->next == 0xfffffffe) {
  Key key = *input->key;
  Value value = *input->value;
  *(volatile unsigned*)&entry->next = 0xffffffff;
  *(volatile unsigned*)&entry->key.b = key.b;
  entry->value = value;
  entry->key.a = key.a;
  return;
 }
 unsigned freeIndex = hash;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != 0xfffffffe);
 Entry* freeEntry = &t->entries[freeIndex];
 unsigned home = GetHash(entry->key) & t->mask;
 if (home == hash) {
  if (freeEntry) { freeEntry->next=entry->next; freeEntry->key=entry->key; freeEntry->value=entry->value; }
  entry->key = *input->key;
  entry->value = *input->value;
  *(volatile unsigned*)&entry->next = freeIndex;
 } else {
  home = GetHash(entry->key) & t->mask;
  Entry* prev = &t->entries[home];
  while (prev->next != hash) prev = &t->entries[prev->next];
  if (freeEntry) { freeEntry->next=entry->next; freeEntry->key=entry->key; freeEntry->value=entry->value; }
  prev->next = freeIndex;
  entry->key = *input->key;
  entry->value = *input->value;
  *(volatile unsigned*)&entry->next = 0xffffffff;
 }
}
