namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct Stub { unsigned GetDword_0x10(); };
struct FxValue { virtual Stub* getType(); virtual void unused(); virtual void destroy(int); int refs; char* text; unsigned capacity; unsigned length; };
struct FxEntry { FxValue* value; };
struct FUN_00A08C30_this { void Remove(int*); };
struct FxTable { bool FUN_00A09390(const char*); };
extern FUN_00A08C30_this* DAT_00C3FD28;
extern FxTable DAT_00C3FD30;
struct FUN_00A099C0_this { FxEntry* entry; FUN_00A099C0_this& FUN_00A099C0(const FUN_00A099C0_this&); };
// Assigns a shared string entry and releases the previous entry.
// FUNCTION: 0x00A099C0
FUN_00A099C0_this& FUN_00A099C0_this::FUN_00A099C0(const FUN_00A099C0_this& other) {
 if (this != &other) {
  if (entry) {
   FxValue* p = entry->value;
   FxValue* key = p;
   if (p && p->refs == 1) {
    if (!p->text) {
     char* s = (char*)OC3Ent::Face::FxAlloc(16);
     char* old = p->text;
     p->text = s;
     unsigned size = p->capacity;
     p->capacity = 16;
     (volatile unsigned&)p->length = 0;
     OC3Ent::Face::FxFree(old, size);
    }
    p->text[p->length] = 0;
    DAT_00C3FD30.FUN_00A09390(p->text);
    DAT_00C3FD28->Remove((int*)&key);
    entry = 0;
   }
   if (--p->refs == 0) {
    unsigned size = p->getType()->GetDword_0x10();
    p->destroy(0);
    OC3Ent::Face::FxFree(p, size);
   }
  }
  entry = other.entry;
  if (entry) ++entry->value->refs;
 }
 return *this;
}

