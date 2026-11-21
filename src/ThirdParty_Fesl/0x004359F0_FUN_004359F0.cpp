#include <string.h>
namespace Fesl { class Allocator { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* Allocate(unsigned, int); static Allocator* GetInstance(); }; }
namespace Physics { class MemoryReadStream { public: void vfunction8(const char*); }; }
typedef struct { int data[36]; } Item;
namespace eastl { template<class T> struct vector { T* first; T* last; T* end; Physics::MemoryReadStream name; void FUN_00434ED0(T*, T*); }; }
typedef eastl::vector<Item*> Vec;
void FUN_00433800();
__forceinline void append(Vec* v, Item* p) { if (v->last < v->end) { Item** at = v->last++; if (at) *at = p; } else v->FUN_00434ED0(v->last, &p); }
// Copies an item into allocated storage and appends it to the collection.
// FUNCTION: 0x004359F0
void __fastcall FUN_004359F0(Vec** self, void*, Item* source) {
 if (!*self) {
  FUN_00433800();
  if (!*self) {
   Vec* p = (Vec*)Fesl::Allocator::GetInstance()->Allocate(16, 0);
   *self = p;
   if (p) { p->first = 0; p->last = 0; p->end = 0; p->name.vfunction8("EASTL vector"); }
  }
 }
 Item* p = (Item*)Fesl::Allocator::GetInstance()->Allocate(0x90, 0);
 Item* volatile copy = p;
 if (p) memset(p, 0, 0x90);
 *p = *source;
 Vec* v = *self;
 if (v->last < v->end) { Item** at = v->last++; if (at) *at = p; } else v->FUN_00434ED0(v->last, (Item**)&copy);
}



