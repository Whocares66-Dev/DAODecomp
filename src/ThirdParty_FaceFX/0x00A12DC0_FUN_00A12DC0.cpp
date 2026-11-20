namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA0;
OC3Ent::Face::FxClass* fun_00A12A70();
OC3Ent::Face::FxObject* __cdecl FUN_00A12D50();
// Creates class metadata for FxNamedObject (base FxObject).
// FUNCTION: 0x00A12DC0
OC3Ent::Face::FxClass* fun_00A12DC0() {
 return new OC3Ent::Face::FxClass("FxNamedObject", 0, (int)(DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = fun_00A12A70())), 8, FUN_00A12D50);
}
