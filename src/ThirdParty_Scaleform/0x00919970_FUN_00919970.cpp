#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)


struct ResourceIdHandle { unsigned unk0; int unk4; GRefCountBaseImpl* resource; __forceinline unsigned GetHash() const { return (unk0 >> 8) ^ unk0; } ResourceIdHandle& operator=(const ResourceIdHandle&); };
struct GFxRecord4 { unsigned hash; ResourceIdHandle value; __forceinline unsigned GetHash(unsigned mask) const { return value.GetHash() & mask; } GFxRecord4& operator=(const GFxRecord4&); };
struct Table { int count; unsigned mask; GFxRecord4 entries[1]; };
class FUN_00919070_Context { public: Table* table; void FUN_00919070(unsigned); void FUN_00919970(const ResourceIdHandle*, unsigned); };
// Inserts a resource handle into the hash table, relocating an existing entry when needed.
// FUNCTION: 0x00919970
void FUN_00919070_Context::FUN_00919970(const ResourceIdHandle* value, unsigned hash) {
 if (!table) FUN_00919070(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_00919070((volatile unsigned&)table->mask * 2 + 2);
 hash &= table->mask;
 ++table->count;
 GFxRecord4* entry = &table->entries[hash];
 if (entry->hash == (unsigned)-2) {
  entry->hash = -1;
  entry->value.unk0 = value->unk0;
  entry->value.unk4 = value->unk4;
  entry->value.resource = value->resource;
  if (!entry->value.unk4 && entry->value.resource) entry->value.resource->AddRef();
 } else {
  unsigned mask = table->mask;
  unsigned next = hash;
  do { next = (next + 1) & mask; } while (table->entries[next].hash != (unsigned)-2);
  GFxRecord4* empty = &table->entries[next];
  if (entry->GetHash(mask) == hash) {
   if (empty) *empty = *entry;
   entry->value = *value;
   entry->hash = next;
  } else {
   GFxRecord4* prev = &table->entries[entry->GetHash(mask)];
   while (prev->hash != hash) prev = &table->entries[prev->hash];
   if (empty) *empty = *entry;
   prev->hash = next;
   entry->value = *value;
   entry->hash = -1;
  }
 }
}
