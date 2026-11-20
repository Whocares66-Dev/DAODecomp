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
OC3Ent::Face::FxObject* __cdecl FUN_00A17860();
// Creates class metadata for FxPhonemeMap.
// FUNCTION: 0x00A178D0
OC3Ent::Face::FxClass* fun_00A178D0() {
 return new OC3Ent::Face::FxClass("FxPhonemeMap", 0, (int)(DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = fun_00A12A70())), 0x1c, FUN_00A17860);
}

