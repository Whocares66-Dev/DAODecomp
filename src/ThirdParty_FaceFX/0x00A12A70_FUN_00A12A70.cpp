namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, void*, int, int, FxObject* (__cdecl*)());
};
} }
OC3Ent::Face::FxObject* __cdecl FUN_00A12A50();
// Creates class metadata for FxObject.
// FUNCTION: 0x00A12A70
OC3Ent::Face::FxClass* fun_00A12A70() {
 return new OC3Ent::Face::FxClass("FxObject", 0, 0, 4, FUN_00A12A50);
}

