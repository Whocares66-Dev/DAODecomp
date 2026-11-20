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
extern OC3Ent::Face::FxClass* DAT_00C4BDC0;
OC3Ent::Face::FxClass* FUN_00A15510();
OC3Ent::Face::FxObject* __cdecl FUN_00A18390();
// Creates class metadata for FxEmotionsWeightNode.
// FUNCTION: 0x00A18400
OC3Ent::Face::FxClass* fun_00A18400() {
 return new OC3Ent::Face::FxClass("FxEmotionsWeightNode", 0, (int)(DAT_00C4BDC0 ? DAT_00C4BDC0 : (DAT_00C4BDC0 = FUN_00A15510())), 0x44, FUN_00A18390);
}
