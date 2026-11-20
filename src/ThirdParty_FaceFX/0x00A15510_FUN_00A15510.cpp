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
extern OC3Ent::Face::FxClass* DAT_00C4BDB0;
OC3Ent::Face::FxClass* FUN_00A13DB0();
OC3Ent::Face::FxObject* __cdecl FUN_00A15490();
// Creates class metadata for FxGenericTargetNode.
// FUNCTION: 0x00A15510
OC3Ent::Face::FxClass* fun_00A15510() {
 return new OC3Ent::Face::FxClass("FxGenericTargetNode", 0, (int)(DAT_00C4BDB0 ? DAT_00C4BDB0 : (DAT_00C4BDB0 = FUN_00A13DB0())), 0x44, FUN_00A15490);
}
