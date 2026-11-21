#include <math.h>
struct EntryValue { char pad0[16]; unsigned hash; };
struct Entry { int next; EntryValue* value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
void __fastcall FUN_0090B3D0(Table**);
struct FUN_00980080_Class { Table* table; void FUN_00980180(unsigned); void FUN_00980080(EntryValue* const&, unsigned); };
// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x00980180
void FUN_00980080_Class::FUN_00980180(unsigned size) {
 if (size <= 0) { FUN_0090B3D0(&table); return; }
 unsigned capacity;
 if (size < 8) capacity = 8;
 else { float n = (float)log((float)(size - 1)); n = (float)(n / 0.6931471824645996); n = (float)(n + 1.0); capacity = 1 << (unsigned)n; }
 FUN_00980080_Class result; result.table = 0;
 result.table = (Table*)GMemory::Alloc(capacity * 8 + 8);
 result.table->count = 0;
 result.table->mask = capacity - 1;
 for (unsigned i = 0; i < capacity; ++i) result.table->entries[i].next = -2;
 if (table) {
  unsigned mask = table->mask;
  for (unsigned i = 0; i <= mask; ++i) {
   Entry* e = &table->entries[i];
   if (e->next != -2) { result.FUN_00980080(e->value, e->value->hash); e->next = -2; }
  }
  GMemory::Free(table);
 }
 table = result.table;
}

