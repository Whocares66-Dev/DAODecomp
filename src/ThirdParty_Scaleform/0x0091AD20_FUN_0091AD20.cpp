#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void __stdcall Free(void*); }
struct GLock { void Lock(); void Unlock(); };
struct Data { unsigned length, capacity; volatile long refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Entry { unsigned unk0, unk4, unk8, unkC; }; struct NodeData { int unk0; unsigned unk4; int unk8; Entry entries[1]; };
struct Node { NodeData* unk0; };
struct Anonymous { Node* unk0; unsigned unk4; bool FUN_00918000(const Anonymous*); };
struct InputThing { Object* thing; };
struct ResultThing { Node* owner; unsigned index; };
struct ThisThing { ResultThing* FUN_00918F60(ResultThing*, InputThing*); };
struct SlotOwner {};

GFxResource* __fastcall FUN_00918190(unsigned*, void*, SlotOwner*);
struct HashThing { char pad0[0x70]; int unk70; char pad74[0x50]; GLock lock; char padC5[0x17]; ThisThing table; };
struct NodeThing { char pad0[0x1c]; HashThing* unk1C; };
struct MovieThing { char pad0[0x10]; NodeThing* unk10; char pad14[8]; SlotOwner owner; };
struct GFxMovieDefImpl { char pad0[0x1c]; MovieThing* unk1C; GFxResource* FUN_0091AD20(const char*); };
// Looks up a named resource in the movie's resource table.
// FUNCTION: 0x0091AD20
GFxResource* GFxMovieDefImpl::FUN_0091AD20(const char* name) {
 if (!name) return 0;
 Object* str = (Object*)&name;
 str->FUN_0090F2A0(name);
 HashThing* lock = 0;
 HashThing* p = unk1C->unk10->unk1C;
 if (p->unk70 < 2) { lock = p; p->lock.Lock(); }
 struct { union { InputThing input; Anonymous pos; }; ResultThing result; } locals; locals.input.thing = str;
 _ReadWriteBarrier();

 unk1C->unk10->unk1C->table.FUN_00918F60(&locals.result, &locals.input);
 Node* owner = locals.result.owner; unsigned index = locals.result.index; locals.pos.unk0 = owner; locals.pos.unk4 = index;
 locals.result.owner = 0; locals.result.index = 0;
 if (locals.pos.FUN_00918000((Anonymous*)&locals.result)) {
  if (lock) lock->lock.Unlock();
  Data* d = str->data; if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
  return 0;
 }
 MovieThing* movie = unk1C; __assume(movie != 0);
 Entry* entry = &owner->unk0->entries[index]; __assume(entry != 0);
 GFxResource* resource = FUN_00918190(&entry->unk4, owner->unk0, &movie->owner);
 if (lock) lock->lock.Unlock();
 Data* d = str->data; if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) GMemory::Free(d);
 return resource;
}







