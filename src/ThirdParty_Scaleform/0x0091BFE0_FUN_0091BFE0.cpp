#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GLock { void Lock(); void Unlock(); };
struct GFxResource { void Release(); };
struct RefOps { void (__thiscall *add)(void*); void (__fastcall *release)(void*, int); };
struct Font { void* unk0; int unk4; RefOps* unk8; char padC[0x10]; unsigned unk1C; };
struct GFxFontData : Font { GFxFontData(const char*, int) throw(); __forceinline void* operator new(size_t) throw() { void* p=GMemory::Alloc(0x48); if (p) { ((Font*)p)->unk4=0x56471e89; ((Font*)p)->unk8=(RefOps*)0x9fe1234a; } return p; } char pad20[0x28]; };
struct GFxFontResource : GFxResource { GFxFontResource(Font* volatile, int) throw(); char pad[0x2c]; };
struct Pair { GFxResource* resource; int value; };
struct Key { unsigned value; Key(const Key& k) { value=k.value; } };
struct Entry { char* name; Key key; int unk8; };
struct Entries { Entry* data; unsigned count; };
struct ResourceArray { GFxResource** data; unsigned count; void FUN_00918730(unsigned); };
struct State { char pad[0x1c]; int unk1C; char pad20[0x20]; ResourceArray array; int unk48; GLock lock; bool FUN_0091B9A0(Key, void*, int); bool FUN_0091BFE0(Entries*); };
// Creates font resources for the entries and appends an empty resource slot.
// FUNCTION: 0x0091BFE0
bool State::FUN_0091BFE0(Entries* entries) {
 unsigned count = entries->count;
 unsigned i = 0;
 if (i < count) do {
  Entry* entry = &entries->data[i];
  Pair pair; pair.resource = 0; pair.value = (int)&unk1C;
  GFxFontData* font = 0;
  void* fmem=GFxFontData::operator new(0x48); if (fmem) { const char* name=entry->name+12; font = &((GFxFontData*)fmem)->GFxFontData::GFxFontData(name, 0); } else font=0;
  font->unk1C |= 0x40;
  void* mem = GMemory::Alloc(0x2c);
  GFxFontResource* p = mem ? new(mem) GFxFontResource(font, (int)&unk1C) : 0;
  if (pair.resource) pair.resource->Release();
  pair.resource = p;
  { const char* name=entry->name+12; _ReadWriteBarrier(); FUN_0091B9A0(entry->key, &pair.resource, (int)name); }
  font->unk8->release(font, 0);
  if (pair.resource) pair.resource->Release();
 } while (++i < entries->count);
 lock.Lock();
 ResourceArray* a = &array;
 unsigned n = a->count+1;
 a->FUN_00918730(n);
 GFxResource** slot = &array.data[n-1];
 if (*slot) (*slot)->Release();
 *slot = 0;
 lock.Unlock();
 return true;
}










