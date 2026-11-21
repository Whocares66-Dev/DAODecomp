#include <math.h>
struct Entry { unsigned next, hash, value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Holder;
void __fastcall FUN_0099E960(Holder*);
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct HashTable {
 Table* table;
 void FUN_00972D00(unsigned*, unsigned);
 void FUN_00973510(unsigned);
};
// Resizes the hash table and reinserts its occupied entries.
// FUNCTION: 0x00973510
void HashTable::FUN_00973510(unsigned size) {
 if (size <= 0) { FUN_0099E960((Holder*)this); return; }
 unsigned capacity;
 if (size < 8) capacity = 8;
 else {
  size--;
  float a = (float)log((float)size);
  float b = (float)(a / 0.6931471824645996);
  float c = (float)(b + 1.0);
  capacity = 1 << (unsigned)c;
 }
 HashTable temp;
 temp.table = 0;
 temp.table = (Table*)GMemory::Alloc(capacity * 12 + 8);
 temp.table->count = 0;
 temp.table->mask = capacity - 1;
 for (unsigned i = 0; i < capacity; ++i) temp.table->entries[i].next = -2;
 if (table) {
  unsigned n = table->mask;
  for (unsigned i = 0; i <= n; ++i) {
   Entry* e = &table->entries[i];
   if (e->next != (unsigned)-2) {
    temp.FUN_00972D00(&e->value, (e->value >> 6) ^ e->value);
    e->next = -2;
   }
  }
  GMemory::Free(table);
 }
 table = temp.table;
}

