#include <new>
#include <string.h>

struct GASAsBroadcaster { int pad0; unsigned int unk4; unsigned int unk8; GASAsBroadcaster(int arg) throw(); };
struct GASAsBroadcasterCtorFunction {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30();
    virtual GASAsBroadcaster* vfunction13(int arg);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }

#pragma pack(push, 4)
struct GASValue { unsigned char type; char pad[3]; double number; void FUN_00983360(); };
#pragma pack(pop)
struct GASObject { char pad[0x20]; void* unk20; bool FUN_009C7860(void*, void*, GASValue*); };
struct GASBitmapData : GASObject { bool FUN_009A5210(void*, const char***, GASValue*); };
struct Image { virtual void unused(); virtual unsigned width(); virtual unsigned height(); };
struct Bitmap { char pad[12]; Image* image; };
// Retrieves bitmap dimensions or delegates property lookup.

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Item;
struct Ops { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ObjectOps { void* slots[20]; bool (__thiscall *check)(void*, void*, void*, int); };
struct Object { ObjectOps* vtable; };
struct Item { char pad[8]; Ops* ops; int unkC; Object object; };
struct Entry { Ref* ref; Item* item; };
struct Table { Entry* entries; unsigned count; };
template<class T, class E> struct GASPrototype { char pad[0x4c]; Table* table; bool FUN_009A54E0(void*, GASPrototype*); };
struct GASBitmapData; struct GASEnvironment;
// Searches the prototype's entries for a matching object.

// From src/ThirdParty_Scaleform/0x009A4CD0_FUN_009A4CD0.cpp
// FUNCTION: 0x009A4CD0
GASAsBroadcaster* GASAsBroadcasterCtorFunction::vfunction13(int arg) {
    GASAsBroadcaster* p = (GASAsBroadcaster*)GMemory::Alloc(0x3c);
    if (p != 0) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASAsBroadcaster(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009A5210_FUN_009A5210.cpp
// FUNCTION: 0x009A5210
bool GASBitmapData::FUN_009A5210(void* a, const char*** name, GASValue* value) {
    Bitmap* bitmap = (Bitmap*)unk20;
    if (bitmap) {
        if (strcmp(**name, "width") == 0) {
            Image* image = bitmap->image;
            unsigned n = image ? image->width() : 0;
            if (value->type >= 5) value->FUN_00983360();
            value->type = 3;
            value->number = (double)n;
            return true;
        }
        if (strcmp(**name, "height") == 0) {
            Image* image = bitmap->image;
            unsigned n = image ? image->height() : 0;
            if (value->type >= 5) value->FUN_00983360();
            value->type = 3;
            value->number = (double)n;
            return true;
        }
    }
    return FUN_009C7860(a, name, value);
}

// From src/ThirdParty_Scaleform/0x009A54E0_FUN_009A54E0.cpp
// FUNCTION: 0x009A54E0
bool GASPrototype<GASBitmapData,GASEnvironment>::FUN_009A54E0(void* a, GASPrototype* b) {
 if (this == b) return true;
 if (table) {
  unsigned n = table->count;
  for (unsigned i = 0; i < n; ++i) {
   Entry* e = &table->entries[i];
   if (e->item && !e->ref->flag) {
    Ref* ref = e->ref; if (ref && --ref->count == 0) GMemory::Free(ref);
    e->ref = 0; e->item = 0;
   }
   Item* p = e->item;
   if (p) {
    p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
    if (p->object.vtable->check(&p->object, a, b, 1)) { p->ops->second(p, 0); return true; }
    p->ops->second(p, 0);
   }
  }
 }
 return false;
}
