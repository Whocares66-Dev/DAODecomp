namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, int, FxClass*, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* FUN_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A0B3A0();
// Creates class metadata for FxActor.
// FUNCTION: 0x00A0B410
OC3Ent::Face::FxClass* fun_00A0B410() {
 return new OC3Ent::Face::FxClass("FxActor", 3, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FUN_00A12DC0()), 0x60a4, FUN_00A0B3A0);
}
