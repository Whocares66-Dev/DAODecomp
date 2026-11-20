namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxLinkFn { public: virtual ~FxLinkFn(); char pad[0x20]; };
} }
class FxName;
void __fastcall FUN_00A0CCF0(FxName**);
struct FxArray {
    void* unk24; unsigned unk28; unsigned unk2C;
    ~FxArray() { OC3Ent::Face::FxFree(unk24, unk28); unk24 = 0; unk2C = 0; unk28 = 0; }
};
struct FxNameMember { FxName* value; ~FxNameMember() { FUN_00A0CCF0(&value); } };
namespace OC3Ent { namespace Face {
class FxQuadraticLinkFn : public FxLinkFn {
    FxArray array;
    FxNameMember name;
public: virtual ~FxQuadraticLinkFn();
};
// Destroys the name and allocated array before its base.
// FUNCTION: 0x00A10F10
FxQuadraticLinkFn::~FxQuadraticLinkFn() {}
} }
