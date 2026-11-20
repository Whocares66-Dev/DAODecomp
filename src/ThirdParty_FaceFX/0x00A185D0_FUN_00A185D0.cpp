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
OC3Ent::Face::FxClass* FxFace_CreateFxFaceGraphNodeClass();
OC3Ent::Face::FxObject* __cdecl FUN_00A18570();
// Creates class metadata for FxCurrentTimeNode.
// FUNCTION: 0x00A185D0
OC3Ent::Face::FxClass* fun_00A185D0() {
 return new OC3Ent::Face::FxClass("FxCurrentTimeNode", 0, (int)(DAT_00C4BDB0 ? DAT_00C4BDB0 : (DAT_00C4BDB0 = FxFace_CreateFxFaceGraphNodeClass())), 0x44, FUN_00A18570);
}
