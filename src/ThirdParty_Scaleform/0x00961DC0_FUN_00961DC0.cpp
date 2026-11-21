#include <math.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }

struct Entry { int hash; unsigned key; int unk8; GFxResource* resource; };
struct Table { unsigned count; unsigned mask; Entry entries[1]; };
class FUN_00961DC0_Context {
public:
 Table* table;
 void FUN_00918B90();
 void FUN_009624F0(unsigned*, unsigned);
 void FUN_00961DC0(unsigned);
};
// Resizes a hash table and transfers its occupied entries.
// FUNCTION: 0x00961DC0
void FUN_00961DC0_Context::FUN_00961DC0(unsigned size) {
 if (size <= 0) { FUN_00918B90(); return; }
 unsigned n;
 if (size < 8) n = 8;
 else {
  float x = (float)log((float)(size - 1));
  x = (float)(x / 0.6931471824645996);
  x = (float)(x + 1.0);
  n = 1 << (unsigned)x;
 }
 FUN_00961DC0_Context tmp;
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
    
    unsigned char* bytes = (unsigned char*)&e->key;
    unsigned j = 4; unsigned hash = 0x1505; do { unsigned char c = bytes[--j]; hash = hash * 0x1003f + c; } while (j > 0);
    tmp.FUN_009624F0(&e->key, hash);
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



