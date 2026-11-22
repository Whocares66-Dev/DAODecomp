#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)
struct GFxInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual unsigned f4(int); };
struct Pair { GFxInterface* object; int value; };
struct EntryValue { int flag; void* source; bool FUN_0090B110(int*); };
namespace Math {  }
struct Entry { int next; unsigned hash; EntryValue state; };
struct Table { int count; unsigned mask; Entry entries[1]; };
// Removes a matching entry from the hash table.
// FUNCTION: 0x0090B410
void __fastcall FUN_0090B410(Table** self, void*, Pair* key) {
 if (*self) {
  unsigned hash = key->object ? key->object->f4(key->value) : 0;
  unsigned current = (*self)->mask & hash;
  Entry* entry = &(*self)->entries[current];
  if (entry->next != -2 && entry->hash == current) {
   unsigned target = current;
   unsigned previous = -1;

   while (entry->hash != target || !entry->state.FUN_0090B110((int*)key)) {
    previous = current;
    current = entry->next;
    if (current == -1) return;
    entry = &(*self)->entries[current];
   }
   if (target == current) {
    if (entry->next != -1) {
     Entry* next = &(*self)->entries[entry->next];
     entry->next = -2;
     ((Math::VectorUA4f*)entry)->Math::VectorUA4f::VectorUA4f(next);
     entry = next;
    }
   } else {
    Table* table = *(Table* volatile*)self;
    table->entries[previous].next = *(volatile int*)&entry->next;
   }
   entry->next = -2;
   --(*self)->count;
  }
 }
}



