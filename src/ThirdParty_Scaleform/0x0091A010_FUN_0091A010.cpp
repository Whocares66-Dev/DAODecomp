#include "GRefCountBaseImpl.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct RefPayload { int count; GFxResource* object; };
struct RefInput { unsigned* base; RefPayload* payload; };
class ResourceRef { public: unsigned key; int count; GFxResource* object; __forceinline unsigned GetHash() const { return (key >> 8) ^ key; } void Assign(const RefInput&); };
class GFxRecord4 { public: unsigned link; ResourceRef ref; __forceinline unsigned GetHash(unsigned mask) const { return ref.GetHash() & mask; } GFxRecord4& operator=(const GFxRecord4&); };
struct Table { unsigned count, mask; GFxRecord4 entries[1]; };
class FUN_00919070_Context { public: Table* table; void FUN_00919070(unsigned); void FUN_0091A010(const RefInput&, unsigned); };
// Inserts an entry into a chained hash table, relocating an occupied bucket if needed.
// FUNCTION: 0x0091A010
void FUN_00919070_Context::FUN_0091A010(const RefInput& input, unsigned hash) {
 volatile int dummy = 0;
 if (!table) FUN_00919070(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_00919070(table->mask * 2 + 2);
 hash &= table->mask;
 ++table->count;
 GFxRecord4* entry = &table->entries[hash];
 if (entry->link == 0xfffffffe) {
  unsigned key = *input.base;
  int count = input.payload->count;
  GFxResource* object = input.payload->object;
  if (!count && object) reinterpret_cast<GRefCountBaseImpl*>(object)->AddRef();
  entry->link = -1;
  entry->ref.key = key;
  entry->ref.count = count;
  entry->ref.object = object;
  if (!count && object) { reinterpret_cast<GRefCountBaseImpl*>(object)->AddRef(); object->Release(); }
 } else {
  unsigned mask = table->mask;
  unsigned next = hash;
  do { next = (next + 1) & mask; } while (table->entries[next].link != 0xfffffffe);
  GFxRecord4* dest = &table->entries[next];
  if (entry->GetHash(mask) == hash) {
   if (dest) *dest = *entry;
   entry->ref.Assign(input);
   entry->link = next;
  } else {
   GFxRecord4* prev = &table->entries[entry->GetHash(mask)];
   while (prev->link != hash) prev = &table->entries[prev->link];
   if (dest) *dest = *entry;
   prev->link = next;
   entry->ref.Assign(input);
   entry->link = -1;
  }
 }
}



