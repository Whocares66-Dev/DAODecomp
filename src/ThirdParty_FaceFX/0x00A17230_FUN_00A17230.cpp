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
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A171C0();
// Creates class metadata for FxAnimCurve.
// FUNCTION: 0x00A17230
OC3Ent::Face::FxClass* fun_00A17230() {
 return new OC3Ent::Face::FxClass("FxAnimCurve", (OC3Ent::Face::FxClass*)1, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x20, FUN_00A171C0);
}
