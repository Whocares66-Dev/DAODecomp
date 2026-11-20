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
OC3Ent::Face::FxObject* __cdecl Stub_ReturnZero();
// Creates class metadata for FxActorInstance (base FxNamedObject).
// FUNCTION: 0x00A0B8A0
OC3Ent::Face::FxClass* fun_00A0B8A0() {
 return new OC3Ent::Face::FxClass("FxActorInstance", 0, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x48, Stub_ReturnZero);
}
