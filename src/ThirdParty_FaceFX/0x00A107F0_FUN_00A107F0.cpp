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
extern OC3Ent::Face::FxClass* DAT_00C4BD6C;
OC3Ent::Face::FxClass* fun_00A10120();
namespace Stub { OC3Ent::Face::FxObject* __cdecl ReturnZero(); }
// Creates class metadata for FxClampedLinearLinkFn.
// FUNCTION: 0x00A107F0
OC3Ent::Face::FxClass* fun_00A107F0() {
 return new OC3Ent::Face::FxClass("FxClampedLinearLinkFn", 0, (int)(DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = fun_00A10120())), 0x3c, Stub::ReturnZero);
}

