#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct GFxArrayData { void* data; unsigned size, capacity; void FUN_00924320(unsigned); };
struct Entry { int link; int key[4]; GFxArrayData array; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct FUN_0097F560Owner { Table* table; void FUN_0097F170(const int*, unsigned); };
struct HashSet { Table* table; void FUN_0097F2A0(); void FUN_0097F3F0(unsigned); };
// Resizes the hash table and reinserts its occupied entries.
// FUNCTION: 0x0097F3F0
void HashSet::FUN_0097F3F0(unsigned n) {
 if (n <= 0) { FUN_0097F2A0(); return; }
 unsigned size;
 if (n < 8) size=8;
 else { float f=(float)log((float)(n-1)); f=(float)(f / 0.6931471824645996); f=(float)(f+1.0); size=1 << (unsigned)f; }
 HashSet temp; temp.table=0;
 temp.table=(Table*)GMemory::Alloc(size*32+8);
 temp.table->count=0; temp.table->mask=size-1;
 for(unsigned i=0;i<size;i++) temp.table->entries[i].link=-2;
 if(table) {
  unsigned count=table->mask;
  for(unsigned i=0; i<=count; ++i) {
   Entry* e=&table->entries[i];
   if(e->link != -2) {
    int* key=e->key; unsigned hash=key[1]; if(key[0]&0x20000) hash ^= (short)key[2];
    ((FUN_0097F560Owner*)&temp)->FUN_0097F170(key,hash);
    e->array.FUN_00924320(0); if(e->array.data) GMemory::Free(e->array.data); e->link=-2;
   }
  }
  GMemory::Free(table);
 }
 table=temp.table; temp.table=0; temp.FUN_0097F2A0();
}


