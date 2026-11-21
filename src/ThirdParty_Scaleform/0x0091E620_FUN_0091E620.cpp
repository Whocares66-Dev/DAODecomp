extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
namespace GMemory { void* __stdcall Alloc(unsigned); }
class Font { public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual unsigned f34(); virtual char* f38(); virtual bool f3c();
 char pad4[0x18]; unsigned flags;
};
struct ResEntry { GFxResource* resource; int value; };
class GFxFontResource : public GFxResource { public: char padC[0x20]; GFxFontResource(Font* volatile, int) throw(); void* operator new(unsigned n) { return GMemory::Alloc(n); } };
int __stdcall FUN_0090F000(char*,char*);
class FUN_0091D7F0_Object { public: volatile unsigned count; ResEntry* entries; char pad8[0x14]; volatile bool active; void FUN_0091D7F0(ResEntry*, unsigned); };
struct Node { int unk0; Font* font; unsigned index; Node* next; };
struct Iterator { Node** list; Node* node;
 __forceinline Iterator(Node** p) : list(p),node(*p) {}
 __forceinline void Next() { if(node) node=node->next; else node=*list; }
 __forceinline ~Iterator() {}
};
struct Data { char pad0[0xb0]; Node* head; };
struct Link { char pad0[0x1c]; Data* data; };
struct Container { char pad0[0x10]; Link* link; char pad14[8]; FUN_0091D7F0_Object table; };
struct Item { char pad0[0x1c]; Container* container; };
struct Context { char pad0[0x48]; Item** items; unsigned count; };
class GFxFontResourceCreator { public: bool FUN_0091E620(Font*, ResEntry*, Context*); };
// Searches font resources and creates one when no existing resource matches.
// FUNCTION: 0x0091E620
bool GFxFontResourceCreator::FUN_0091E620(Font* font, ResEntry* out, Context* context) {
 for (unsigned i=0; i<context->count; ++i) {
  Item* item=context->items[i];
  for (Iterator it(&item->container->link->data->head); it.node; it.Next()) {
   Node* node=it.node;
   Font* other=node->font;
   if (other->f34() > 0) {
    unsigned flags=other->flags & 0x303;
    char* name=other->f38();
    if (((((flags & 0x300) ? 0x300 : 0) | (flags & 0x10) | 3) & font->flags) == (flags & 0x313)) {
     if (!FUN_0090F000(font->f38(),name)) {
      FUN_0091D7F0_Object* table=&item->container->table;
      unsigned index=node->index;
      if (table->active && index<table->count) {
       ResEntry* entry=&table->entries[index];
       if (entry->resource) ((GRefCountBaseImpl*)entry->resource)->AddRef();
       if (out->resource) out->resource->Release();
       out->resource=entry->resource; out->value=entry->value;
      } else table->FUN_0091D7F0(out,index);
      return true;
     }
    }
   }
  }
 }
 if (!font->f3c() && font->f38()) font->flags |= 0x40;
 if (!out->resource) {
  GFxFontResource* resource=new GFxFontResource(font,out->value);
  if (out->resource) out->resource->Release();
  out->resource=resource;
 }
 _ReadWriteBarrier(); return out->resource != 0;
}



