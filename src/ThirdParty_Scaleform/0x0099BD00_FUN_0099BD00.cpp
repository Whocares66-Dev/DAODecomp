#include <math.h>
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct RefObj { int a,b,c,refs; unsigned hash; void FUN_009802B0(); };
struct Payload { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Value { RefObj* ref; Payload payload; __forceinline void Release() { if (payload.type >= 5) payload.FUN_00983360(); RefObj* p = ref; if (--p->refs == 0) p->FUN_009802B0(); } };
struct Obj { int next; Value value; };
struct Table { unsigned count, mask; Obj entries[1]; };
struct Holder { Table* table; void FUN_00924F90(); };
struct Hash { Table* table; void FUN_0099C120(const Value&, volatile unsigned); void FUN_0099BD00(unsigned); };
// Resizes the hash table and reinserts its live entries.
// FUNCTION: 0x0099BD00
void Hash::FUN_0099BD00(unsigned size) {
 if (size <= 0) { ((Holder*)this)->FUN_00924F90(); return; }
 unsigned n;
 if (size < 8) n = 8;
 else { float a = (float)log((float)(size - 1)); float b = (float)(a / 0.6931471824645996); float c = (float)(b + 1.0); n = 1 << (unsigned)c; }
 Hash temp;
 temp.table = 0;
 temp.table = (Table*)GMemory::Alloc(n * 24 + 8);
 temp.table->count = 0;
 temp.table->mask = n - 1;
 for (unsigned i = 0; i < n; ++i) temp.table->entries[i].next = -2;
 if (table) {
  unsigned count = table->mask;
  for (unsigned i=0; i<=count; ++i) {
   Obj* e = &table->entries[i];
   if (e->next != -2) {
    temp.FUN_0099C120(e->value, e->value.ref->hash);
    e->value.Release();
    e->next = -2;
   }
  }
  GMemory::Free(table);
 }
 table = temp.table;
 temp.table = 0;
 ((Holder*)&temp)->FUN_00924F90();
}



