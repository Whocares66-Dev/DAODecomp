#include "OC3Ent/Face/FxString.h"

int DAT_00C4BDA4;
int FUN_00A12DC0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDA8;
int FUN_00A13220();
extern volatile int DAT_00C4BDAC;
int FUN_00A13CE0();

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
OC3Ent::Face::FxObject* __cdecl ReturnZero();
// Creates class metadata for FxCubicLinkFn.

struct FxName;
void __fastcall FUN_00A0CCF0(FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxArrayNames { FxName* p; int capacity; int count; ~FxArrayNames() { FUN_00A0CCF0(&p); } };
struct FxArray { void* p; int capacity; int count; ~FxArray() { FxFree(p, capacity); p = 0; count = 0; capacity = 0; } };
class FxLinkFn { public: virtual ~FxLinkFn(); int pad[8]; };
class FxNullLinkFn : public FxLinkFn { public: FxArray array; FxArrayNames names; virtual ~FxNullLinkFn(); };
// Destroys the name and allocation arrays and then the link function base.

// From src/ThirdParty_FaceFX/0x00A10400_FUN_00A10400.cpp
// FUNCTION: 0x00A10400
OC3Ent::Face::FxClass* fun_00A10400() {
 return new OC3Ent::Face::FxClass("FxCubicLinkFn", 0, (int)(DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = fun_00A10120())), 0x3c, ReturnZero);
}

// From src/ThirdParty_FaceFX/0x00A10D90_FUN_00A10D90.cpp
// FUNCTION: 0x00A10D90
FxNullLinkFn::~FxNullLinkFn() {}
} }

// From src/ThirdParty_FaceFX/0x00A12E90_FUN_00A12E90.cpp
// FUNCTION: 0x00A12E90
void FUN_00A12E90()
{
  int v = DAT_00C4BDA4;
  if (v == 0) {
    v = FUN_00A12DC0();
    DAT_00C4BDA4 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A132D0_FUN_00A132D0.cpp
// FUNCTION: 0x00A132D0
void FUN_00A132D0()
{
  int v = DAT_00C4BDA8;
  if (v == 0) {
    v = FUN_00A13220();
    DAT_00C4BDA8 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A133A0_FUN_00A133A0.cpp
// FUNCTION: 0x00A133A0
void FUN_00A133A0(OC3Ent::Face::FxString* first, OC3Ent::Face::FxString* last) {
    for (; first != last; first++) {
        if (first != 0) {
            first->~FxString();
        }
    }
}

// From src/ThirdParty_FaceFX/0x00A13D70_FUN_00A13D70.cpp
// FUNCTION: 0x00A13D70
void FUN_00A13D70()
{
    if (DAT_00C4BDAC == 0) {
        DAT_00C4BDAC = FUN_00A13CE0();
    }
}
