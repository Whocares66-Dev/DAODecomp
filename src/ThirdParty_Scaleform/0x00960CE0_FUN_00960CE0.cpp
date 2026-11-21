#include <math.h>
struct Value { unsigned short key, value; };
struct Entry { int next; Value data; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
void __fastcall FUN_0090B3D0(Table**);
struct HashTable { Table* table; void FUN_00960CE0(unsigned); void FUN_009618A0(const Value&, unsigned); };
// Resizes the hash table and reinserts its occupied entries.
// FUNCTION: 0x00960CE0
void HashTable::FUN_00960CE0(unsigned size) {
 if (size <= 0) { FUN_0090B3D0(&table); return; }
 unsigned n;
 if (size < 8) n = 8;
 else {
  float f = (float)log((float)(size - 1));
  f = (float)(f / 0.6931471824645996);
  f = (float)(f + 1.0);
  n = 1 << (unsigned)f;
 }
 HashTable newTable;
 newTable.table = 0;
 newTable.table = (Table*)GMemory::Alloc(n * 8 + 8);
 newTable.table->count = 0;
 newTable.table->mask = n - 1;
 for (unsigned i = 0; i < n; ++i) newTable.table->entries[i].next = -2;
 if (table) {
  unsigned mask = table->mask;
  unsigned i = 0;
  do {
   Entry* e = &table->entries[i];
   if (e->next != -2) { newTable.FUN_009618A0(e->data, e->data.key); e->next = -2; }
   ++i;
  } while (i <= mask);
  GMemory::Free(table);
 }
 table = newTable.table;
}

