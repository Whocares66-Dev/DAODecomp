#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
struct RefPayload { int count; GRefCountBaseImpl* object; };
struct RefInput { void*** base; RefPayload* payload; };
class ResourceRef { public: void* vtable; int unk4; GFxResource* unk8; void Assign(const RefInput&); };
struct HashObject { unsigned FUN_00961670(unsigned); };
struct GFxRecord4 { int unk0; ResourceRef value; GFxRecord4& operator=(const GFxRecord4&); };
struct Table { unsigned count, mask; GFxRecord4 entries[1]; };
class FUN_00961DC0_Context { public: Table* table; void FUN_00961DC0(unsigned); void FUN_00963600(const RefInput&, unsigned); };
// Inserts a resource reference into the hash table.
// FUNCTION: 0x00963600
void FUN_00961DC0_Context::FUN_00963600(const RefInput& input, unsigned index) {
 GFxRecord4* empty; *(GFxRecord4* volatile*)&empty = 0;
 if (!table) FUN_00961DC0(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_00961DC0(table->mask * 2 + 2);
 index &= table->mask;
 ++table->count;
 Table* t = table;
 GFxRecord4* entry = &t->entries[index];
 if (entry->unk0 == -2) {
  void* key = *input.base;
  int count = input.payload->count;
  GRefCountBaseImpl* obj = input.payload->object;
  if (!count && obj) obj->AddRef();
  entry->unk0 = -1;
  entry->value.vtable = key;
  entry->value.unk4 = count;
  entry->value.unk8 = (GFxResource*)obj;
  if (!count && obj) { obj->AddRef(); ((GFxResource*)obj)->Release(); }
 } else {
  unsigned next = index;
  do { next = (next + 1) & t->mask; } while (t->entries[next].unk0 != -2);
  empty = &t->entries[next];
  unsigned mask = t->mask; unsigned n = 4;
  unsigned char* bytes = (unsigned char*)&entry->value;
  unsigned hash = 0x1505;
  do { hash = hash * 0x1003f + bytes[--n]; } while (n > 0);
  if ((hash & mask) == index) {
   if (empty) *empty = *entry;
   entry->value.Assign(input);
   entry->unk0 = next;
  } else {
   unsigned h = ((HashObject*)entry)->FUN_00961670(mask);
   GFxRecord4* prev = &t->entries[h];
   while (prev->unk0 != index) prev = &t->entries[prev->unk0];
   if (empty) *empty = *entry;
   prev->unk0 = next;
   entry->value.Assign(input);
   entry->unk0 = -1;
  }
 }
}





