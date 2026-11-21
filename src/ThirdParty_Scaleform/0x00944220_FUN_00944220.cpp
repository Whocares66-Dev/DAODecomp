#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void*); }

struct Entry { void* data; int unk4, unk8, unkC; GFxResource* resource; void FUN_00943320(int); };
struct Array { Entry** data; unsigned size, capacity; void FUN_00944220(); };
// Releases the entries and clears their array.
// FUNCTION: 0x00944220
void Array::FUN_00944220() {
 unsigned count = size;
 for (unsigned i = 0; i < count; ++i) {
  if (data[i]) {
   Entry* entry = data[i];
   if (entry) {
    if (!entry->unkC && entry->resource) entry->resource->Release();
    entry->FUN_00943320(0);
    if (entry->data) GMemory::Free(entry->data);
    GMemory::Free(entry);
   }
  }
 }
 unsigned cap = capacity;
 size = 0;
 unsigned flags = cap >> 30;
 if (flags == 0 || ((((unsigned short)(flags >> 1) & 1) == 0 || (cap & 0x3fffffff) <= 0) && ((flags & 1) == 0))) {
  capacity = cap & 0xc0000000;
  if (data) GMemory::Free(data);
  data = 0;
 }
}

