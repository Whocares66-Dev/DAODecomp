class RefObj { public: int a,b,c,refs; void FUN_009802B0(); };
class RefCountedStringManager { public: int* FUN_0091FA10(int*, const char*); char pad[0x78]; };
class Value { public: unsigned char type; unsigned char pad1; unsigned short pad2; int pad[3]; bool FUN_00982F20(RefCountedStringManager*); void FUN_00983360(); };
class GASObjectInterface { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(void*, int*, Value*); };
struct Obj { char pad[0x10]; GASObjectInterface object; };
struct State { char pad[0x64]; unsigned char flag : 1; };
struct Data9C { char pad[0x11c]; State* state; };
struct Data98 { char pad[0x50]; unsigned char flags; };
class GFxEditTextCharacter { public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual bool f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual RefCountedStringManager* f22();
 char pad[0x6c]; Obj* obj; char pad74[0x18]; unsigned short flags; char pad8e[0xa]; Data98* data98; Data9C* data9c;
 bool FUN_0092AE50();
};
struct FlagWord { unsigned short value; };
__forceinline int flagtest(FlagWord x) { x.value &= 0x60; if(x.value && x.value!=0x60) return 1; return 0; }
// Tests whether this character is tab enabled.
// FUNCTION: 0x0092AE50
bool GFxEditTextCharacter::FUN_0092AE50() {
 if (f3()) {
 unsigned char disabled = data9c->state ? data9c->state->flag : (data98->flags >> 3) & 1;
 if (!disabled) {
 Obj* p;
 if (!(flags & 0x60) && (p = obj)) {
   Value value; value.type = disabled;
   RefCountedStringManager* manager = f22();
   int str;
   bool found = p->object.f13((char*)manager + 0x78, manager->FUN_0091FA10(&str, "tabEnabled"), &value);
   RefObj* ref = (RefObj*)str;
   if (--ref->refs == 0) ref->FUN_009802B0();
   if (found) { bool result = value.FUN_00982F20(manager); if (value.type >= 5) value.FUN_00983360(); return result; }
   if (value.type >= 5) value.FUN_00983360();
 }
 FlagWord x; x.value=*(volatile unsigned short*)&flags; return !(unsigned char)flagtest(x);
 }
 }
 return false;
}


