#include "OC3Ent/Face/FxLinkFn.h"
#include "OC3Ent/Face/FxQuadraticLinkFn.h"
namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
} }
class FxName;
void __fastcall FUN_00A0CCF0(FxName**);
struct FxArray {
    void* unk24; unsigned unk28; unsigned unk2C;
    ~FxArray() { OC3Ent::Face::FxFree(unk24, unk28); unk24 = 0; unk2C = 0; unk28 = 0; }
};
struct FxNameMember { FxName* value; ~FxNameMember() { FUN_00A0CCF0(&value); } };
namespace OC3Ent { namespace Face {
// Destroys the name and allocated array before its base.
// FUNCTION: 0x00A10F10
FxQuadraticLinkFn::~FxQuadraticLinkFn() {}
} }
