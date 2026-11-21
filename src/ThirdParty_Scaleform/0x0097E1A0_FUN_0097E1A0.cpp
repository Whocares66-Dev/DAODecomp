#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct RefObj { char pad[12]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { RefObj* obj; char flag; };
struct Entry { unsigned next; Value value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Buffer { Table* table; void FUN_0097DA00(const Value&, unsigned); void FUN_009536D0(); void FUN_0097E1A0(unsigned); };
// Rebuilds the table with a power-of-two capacity.
// FUNCTION: 0x0097E1A0
void Buffer::FUN_0097E1A0(unsigned size) {
 if (size <= 0) { FUN_009536D0(); return; }
 unsigned capacity;
 if (size < 8) capacity = 8;
 else { float n = (float)log((float)(size - 1)); n = (float)(n / 0.6931471824645996); n = (float)(n + 1.0); capacity = 1 << (unsigned)n; }
 Buffer temp; temp.table = 0;
 temp.table = (Table*)GMemory::Alloc(capacity * 12 + 8);
 temp.table->count = 0; temp.table->mask = capacity - 1;
 for (unsigned i = 0; i < capacity; ++i) temp.table->entries[i].next = -2;
 if (table) {
  unsigned count = table->mask;
  for (unsigned i = 0; i <= count; ++i) {
   Entry* e = &table->entries[i];
   if (e->next != -2) {
    temp.FUN_0097DA00(e->value, e->value.obj->hash);
    RefObj* obj = e->value.obj; if (--obj->refs == 0) obj->FUN_009802B0();
    e->next = -2;
   }
  }
  GMemory::Free(table);
 }
 table = temp.table; temp.table = 0; temp.FUN_009536D0();
}


