namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
class FUN_009B3C50Class;
struct Ops { void (__fastcall *first)(FUN_009B3C50Class*); void (__fastcall *second)(FUN_009B3C50Class*, int); };
class FUN_009B3C50Class { public: char pad[8]; Ops* ops; bool FUN_009B3C50(unsigned); };
class FUN_00934200Class { public: char pad[0x54]; Ref* ref; FUN_009B3C50Class* object; bool FUN_00934200(unsigned); };
// Releases the reference when its flag is clear, then invokes operations on the retained object.
// FUNCTION: 0x00934200
bool FUN_00934200Class::FUN_00934200(unsigned index) {
 if (object && !ref->flag) {
  Ref* r = ref;
  if (r && --r->count == 0) GMemory::Free(r);
  ref = 0; object = 0;
 }
 FUN_009B3C50Class* p = object;
 if (p) {
  p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
  bool result = p->FUN_009B3C50(index);
  p->ops->second(p, 0);
  return result;
 }
 return false;
}

