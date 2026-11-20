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
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl ReturnZero();
// Creates class metadata for FxFaceGraphNode.
// FUNCTION: 0x00A13DB0
OC3Ent::Face::FxClass* FxFace_CreateFxFaceGraphNodeClass() {
 return new OC3Ent::Face::FxClass("FxFaceGraphNode", 2, (DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x44, ReturnZero);
}
