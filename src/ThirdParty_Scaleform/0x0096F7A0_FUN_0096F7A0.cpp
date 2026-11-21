namespace GMemory { void __stdcall Free(void*); }
struct Entry { char pad[8]; struct Vtable* table; };
struct Vtable { void* unk0; void (__fastcall *release)(Entry*, int); };
struct Storage { Entry** data; unsigned size; unsigned capacity;
 __forceinline void Clear() {
 unsigned x = capacity;
 unsigned flags = x >> 30;
 size = 0;
 if (flags == 0 || (!((unsigned char)(flags >> 1) & 1) || !((x & 0x3fffffff) > 0)) && !(flags & 1)) {
  capacity = x & 0xc0000000;
  if (data) GMemory::Free(data);
  data = 0;
 }
 }
 __forceinline ~Storage() throw() { Clear(); if (data) GMemory::Free(data); }
};
struct Array { int unk0; Storage storage;
 ~Array() throw();
};
// Releases the entries and their backing storage.
// FUNCTION: 0x0096F7A0
Array::~Array() throw() {
 unsigned n = storage.size;
 for (unsigned i=0; i<n; ++i) { Entry* e=storage.data[i]; e->table->release(e,0); }
 storage.Clear();
 }

