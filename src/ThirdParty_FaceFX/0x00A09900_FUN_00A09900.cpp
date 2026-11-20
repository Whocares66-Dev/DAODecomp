namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct Stub { unsigned GetDword_0x10(); };
struct Ref { virtual Stub* vf0(); virtual void vf4(); virtual void vf8(int); int refs; char* text; unsigned capacity; unsigned length; };
struct Entry { Ref* ref; };
struct FxTable { bool FUN_00A09390(const char*); };
struct FUN_00A08C30_this { void Remove(Ref**); };
extern FxTable DAT_00C3FD30;
extern FUN_00A08C30_this* DAT_00C3FD28;
struct FUN_00A09900_this { Entry* entry; void FUN_00A09490(const char*); FUN_00A09900_this* FUN_00A09900(const char*); };
// Releases the current string reference and assigns another string.
// FUNCTION: 0x00A09900
FUN_00A09900_this* FUN_00A09900_this::FUN_00A09900(const char* text) {
 if (entry) {
  Ref* p = entry->ref;
  Ref* volatile key = p;
  if (p && p->refs == 1) {
   if (!p->text) {
    void* mem = OC3Ent::Face::FxAlloc(16);
    char* old = p->text; p->text = (char*)mem; unsigned size = p->capacity; p->capacity = 16; *(volatile unsigned*)&p->length = 0; OC3Ent::Face::FxFree(old, size);
   }
   p->text[p->length] = 0;
   DAT_00C3FD30.FUN_00A09390(p->text);
   
   DAT_00C3FD28->Remove((Ref**)&key);
   entry = 0;
  }
  if (--p->refs == 0) {
   unsigned size = p->vf0()->GetDword_0x10();
   p->vf8(0);
   OC3Ent::Face::FxFree(p, size);
  }
 }
 FUN_00A09490(text);
 return this;
}


