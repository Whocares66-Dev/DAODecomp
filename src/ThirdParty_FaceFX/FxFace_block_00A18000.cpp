
extern volatile int DAT_00C4BDD8;
int FUN_00A17FD0();
extern volatile int DAT_00C4BDDC;
int FUN_00A18400();
extern volatile int DAT_00C4BDE0;
int FUN_00A185D0();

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

// From src/ThirdParty_FaceFX/0x00A18060_FUN_00A18060.cpp
// FUNCTION: 0x00A18060
void FUN_00A18060()
{
    if (DAT_00C4BDD8 == 0) {
        DAT_00C4BDD8 = FUN_00A17FD0();
    }
}

// From src/ThirdParty_FaceFX/0x00A18400_FUN_00A18400.cpp
// FUNCTION: 0x00A18400
OC3Ent::Face::FxClass* fun_00A18400() {
 return new OC3Ent::Face::FxClass("FxEmotionsWeightNode", 0, (int)(DAT_00C4BDC0 ? DAT_00C4BDC0 : (DAT_00C4BDC0 = FUN_00A15510())), 0x44, FUN_00A18390);
}

// From src/ThirdParty_FaceFX/0x00A18490_FUN_00A18490.cpp
// FUNCTION: 0x00A18490
void FUN_00A18490()
{
    if (DAT_00C4BDDC == 0) {
        DAT_00C4BDDC = FUN_00A18400();
    }
}

// From src/ThirdParty_FaceFX/0x00A18690_FUN_00A18690.cpp
// FUNCTION: 0x00A18690
void FUN_00A18690()
{
    if (DAT_00C4BDE0 == 0) {
        DAT_00C4BDE0 = FUN_00A185D0();
    }
}
