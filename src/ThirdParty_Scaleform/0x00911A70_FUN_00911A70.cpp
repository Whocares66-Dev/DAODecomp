#include <new>
#include "GFxPlaceObject2.h"  // verified class header (tools/adopt.py)
struct Object;
struct Unnamed { unsigned char* current; unsigned remaining; void* head; void* FUN_00917640(unsigned); void FUN_009585D0(Object*, int); };
struct Allocator { char pad0[0x10]; Unnamed pool; };
template<class T> struct GArrayDataBase { T* data; unsigned size; unsigned capacity; void Resize(unsigned); };
struct Object { char pad0[0x1c]; char unk1C[0xc]; Allocator* unk28; char pad2C[0x2b8]; unsigned unk2E4; char pad2E8[4]; GArrayDataBase<GFxPlaceObject2*> unk2EC[1]; };
void FUN_009105E0(char*, const char*, ...);
// Reads a placement object and appends it to the current array.
// FUNCTION: 0x00911A70
void __stdcall FUN_00911A70(Object* object, int* tag) {
 if (*tag == 4) FUN_009105E0(object->unk1C, "  PlaceObject\n");
 else if (*tag == 0x1a) FUN_009105E0(object->unk1C, "  PlaceObject2\n");
 else if (*tag == 0x46) FUN_009105E0(object->unk1C, "  PlaceObject3\n");
 Unnamed* pool = &object->unk28->pool;
 void* p;
 if (pool->remaining >= 0x6c) { p = pool->current; pool->current += 0x6c; pool->remaining -= 0x6c; }
 else p = pool->FUN_00917640(0x6c);
 GFxPlaceObject2* placement = p ? &static_cast<GFxPlaceObject2*>(p)->GFxPlaceObject2::GFxPlaceObject2() : 0;
 reinterpret_cast<Unnamed*>(placement)->FUN_009585D0(object, *tag);
 GArrayDataBase<GFxPlaceObject2*>* array = &object->unk2EC[object->unk2E4];
 unsigned size = array->size + 1;
 array->Resize(size);
 array->data[size - 1] = placement;
}


