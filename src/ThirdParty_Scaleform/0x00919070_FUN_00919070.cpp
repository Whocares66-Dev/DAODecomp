#include <math.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }

struct Entry { int hash; unsigned key; int unk8; GFxResource* resource; };
struct Table { unsigned count; unsigned mask; Entry entries[1]; };
class FUN_00919070_Context {
public:
 Table* table;
 void FUN_00918B90();
 void FUN_00919970(unsigned*, unsigned);
 void FUN_00919070(unsigned);
};
// Resizes a hash table and transfers its occupied entries.
// FUNCTION: 0x00919070
void FUN_00919070_Context::FUN_00919070(unsigned size) {
 if (size <= 0) { FUN_00918B90(); return; }
 unsigned n;
 if (size < 8) n = 8;
 else {
  float x = (float)log((float)(size - 1));
  x = (float)(x / 0.6931471824645996);
  x = (float)(x + 1.0);
  n = 1 << (unsigned)x;
 }
 FUN_00919070_Context tmp;
 tmp.table = 0;
 tmp.table = (Table*)GMemory::Alloc(n * 16 + 8);
 tmp.table->count = 0;
 tmp.table->mask = n - 1;
 for (unsigned i = 0; i < n; ++i) tmp.table->entries[i].hash = -2;
 if (table) {
  unsigned count = table->mask;
  unsigned i = 0;
  for (; i <= count; ) {
   Entry* e = &table->entries[i];
   if (e->hash != -2) {
    tmp.FUN_00919970(&e->key, (e->key >> 8) ^ e->key);
    if (!e->unk8 && e->resource) e->resource->Release();
    e->hash = -2;
   }
   ++i;
  }
  GMemory::Free(table);
 }
 table = tmp.table;
 tmp.table = 0;
 tmp.FUN_00918B90();
}


