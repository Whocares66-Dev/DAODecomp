#include <intrin.h>
class GFxResource;
struct Entry { unsigned next; GFxResource* value; };
struct Table { unsigned count, mask; Entry entries[1]; };
static __forceinline unsigned Hash(GFxResource* const& p) { return ((unsigned)p >> 6) ^ (unsigned)p; }
class HashSet {
public:
 Table* table;
 void FUN_0090B900(unsigned);
 Table* FUN_0090B620(GFxResource* const* value, unsigned hash);
};
// Inserts a resource pointer into the chained hash table, relocating collisions.
// FUNCTION: 0x0090B620
Table* HashSet::FUN_0090B620(GFxResource* const* value, unsigned hash) {
 if (!table) FUN_0090B900(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_0090B900(table->mask * 2 + 2);
 Table* t = table;
 unsigned index = (volatile unsigned&)hash;
 _ReadWriteBarrier();
 index &= t->mask;
 _ReadWriteBarrier();
 ++t->count;
 t = table;
 Entry& slot = t->entries[index];
 if (slot.next == (unsigned)-2) {
  slot.next = -1;
  slot.value = *value;
  return t;
 }
 unsigned mask = t->mask;
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & mask; } while (t->entries[freeIndex].next != (unsigned)-2);
 
 Entry* dest = &t->entries[freeIndex];
 if ((Hash(slot.value) & mask) == index) {
  if (dest) { dest->next = slot.next; dest->value = slot.value; }
  slot.value = *value;
  slot.next = freeIndex;
 } else {
  
  unsigned home = Hash(slot.value) & mask;
  Entry* prev = &t->entries[home];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (dest) { dest->next = slot.next; dest->value = slot.value; }
  prev->next = freeIndex;
  slot.value = *value;
  slot.next = -1;
 }
 return t;
}
