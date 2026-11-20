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
extern OC3Ent::Face::FxClass* DAT_00C4BDD4;
OC3Ent::Face::FxClass* FUN_00A17CB0();
OC3Ent::Face::FxObject* __cdecl CreateObject();
// Creates class metadata for FxRefString.
// FUNCTION: 0x00A10030
OC3Ent::Face::FxClass* fun_00A10030() {
 return new OC3Ent::Face::FxClass("FxRefString", 0, (int)(DAT_00C4BDD4 ? DAT_00C4BDD4 : (DAT_00C4BDD4 = FUN_00A17CB0())), 0x14, CreateObject);
}
