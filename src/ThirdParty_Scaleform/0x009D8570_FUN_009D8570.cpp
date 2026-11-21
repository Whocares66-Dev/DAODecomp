#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Holder;
void __fastcall FUN_0099E960(Holder*);
struct Entry { int unk0; int unk4; unsigned short value; unsigned short unkA; };
struct Table { unsigned count; unsigned mask; Entry entries[1]; };
struct HashTable {
 Table* table;
 void FUN_009D8080(const unsigned short*, unsigned);
 void FUN_009D8570(unsigned);
};
// Resizes the hash table and rehashes its occupied entries.
// FUNCTION: 0x009D8570
void HashTable::FUN_009D8570(unsigned size) {
 unsigned offset = 0;
 if (size <= offset) { FUN_0099E960((Holder*)this); return; }
 unsigned n;
 if (size < 8) n = 8;
 else {
  float f = (float)log((float)(size - 1));
  f = (float)(f / 0.6931471824645996);
  f = (float)(f + 1.0);
  n = 1 << (unsigned)f;
 }
 Table* replacement = 0;
 replacement = (Table*)GMemory::Alloc(n * 12 + 8);
 replacement->count = 0;
 replacement->mask = n - 1;
 for (unsigned i = 0; i < n; ++i) replacement->entries[i].unk0 = -2;
 if (table) {
  unsigned mask = table->mask;
  _ReadWriteBarrier();
  unsigned count = mask + 1;
  do {
   Entry* e = (Entry*)((char*)table + offset * 12 + 8);
   if (e->unk0 != -2) {
    const unsigned char* p = (const unsigned char*)&e->value;
    unsigned j = 2;
    unsigned hash = 0x1505;
    do { hash = hash * 0x1003f + p[--j]; } while (j > 0);
    ((HashTable*)&replacement)->FUN_009D8080(&e->value, hash);
    e->unk0 = -2;
   }
   ++offset;
  } while (--count);
  GMemory::Free(table);
 }
 table = replacement;
}



