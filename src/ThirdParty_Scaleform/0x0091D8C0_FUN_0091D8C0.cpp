#include "GRefCountBaseImpl.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)
class GLock { public: void Lock(); void Unlock(); };
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Entry { GFxResource* resource; unsigned value; };
struct State { volatile unsigned count; Entry* volatile entries; GLock lock; };
// Grows the resource array and assigns one entry.
// FUNCTION: 0x0091D8C0
void __fastcall FUN_0091D8C0(State* self, void*, unsigned index, const Entry* value) {
 self->lock.Lock();
 unsigned n = (index + 16) & ~15U;
 if (n > self->count) {
  if (!self->entries) {
   self->entries = (Entry*)GMemory::Alloc(n * sizeof(Entry));
   Entry* p = self->entries;
   for (unsigned i=0; i<n; ++i, ++p) if (p) { p->resource=0; p->value=0; }
  } else {
   Entry* a = (Entry*)GMemory::Alloc(n * sizeof(Entry));
   unsigned i=0;
   Entry* p = a;
   for (unsigned i=0; i<n; ++i, ++p) if (p) { p->resource=0; p->value=0; }
   if (self->count > 0) {
   do {
    Entry* old = &self->entries[i];
    if (old->resource) reinterpret_cast<GRefCountBaseImpl*>(old->resource)->AddRef();
    if (a[i].resource) a[i].resource->Release();
    a[i].resource=old->resource; a[i].value=old->value;
    ++i;
   } while (i<self->count);
   n=(volatile unsigned&)n;
   }
   unsigned oldCount=self->count;
   p=self->entries;
   for (unsigned i=0; i<oldCount; ++i, ++p) if (p->resource) p->resource->Release();
   GMemory::Free(self->entries);
   self->entries=a;
  }
  self->count=n;
 }
 Entry* p=&self->entries[index];
 if (value->resource) reinterpret_cast<GRefCountBaseImpl*>(value->resource)->AddRef();
 if (p->resource) p->resource->Release();
 p->resource=value->resource; p->value=value->value;
 self->lock.Unlock();
}


