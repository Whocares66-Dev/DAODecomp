namespace GMemory { void __stdcall Free(void*); }
struct Ref { char pad[8]; struct VTable { void* unk0; void (__fastcall *release)(Ref*, int); } *vt; };
struct Entry { char pad[16]; Ref* ref; };
struct RefPtr { Ref* p; ~RefPtr() throw() { Ref* r=p; if (r) r->vt->release(r,0); } };
struct Array {
 Entry** data; unsigned size; unsigned capacity;
 __forceinline void clear() {
  unsigned v = capacity; unsigned flags = v >> 30; unsigned char high = (unsigned char)(flags >> 1); size = 0;
  if (!flags || (((high & 1) == 0 || (v & 0x3fffffff) <= 0) && !(flags & 1))) {
   capacity = v & 0xc0000000; if (data) GMemory::Free(data); data = 0;
  }
 }
 ~Array() throw() { clear(); if (data) GMemory::Free(data); }
};
class GASExecuteTag { public: virtual ~GASExecuteTag() throw() {} };
class GFxPlaceObject2 : public GASExecuteTag { public: char pad4[4]; void* unk8; char padC[0x4c]; RefPtr unk58; char pad5C[4]; Array arr; virtual ~GFxPlaceObject2() throw(); };
// Releases the entries and storage owned by the placement tag.
// FUNCTION: 0x00956280
GFxPlaceObject2::~GFxPlaceObject2() throw() {
 unsigned n = arr.size;
 for (unsigned i=0; i<n; ++i) { Entry* e = arr.data[i]; if (e) { Ref* r=e->ref; if (r) r->vt->release(r, 0); GMemory::Free(e); } }
 arr.clear();
 if (unk8) GMemory::Free(unk8);
}


