namespace OC3Ent { namespace Face {
class FxName;
void __cdecl FxFree(void*, unsigned);
class FxLinkFn { public: virtual ~FxLinkFn(); char pad[0x20]; };
} }
void __fastcall FUN_00A0CCF0(OC3Ent::Face::FxName**);
namespace OC3Ent { namespace Face {
struct FxNameArray { FxName* p; ~FxNameArray() { FUN_00A0CCF0(&p); } };
struct FxSqrtLinkFnData { void* unk24; unsigned unk28; unsigned unk2C; ~FxSqrtLinkFnData() { FxFree(unk24, unk28); unk24 = 0; unk2C = 0; unk28 = 0; } };
class FxSqrtLinkFn : public FxLinkFn { public:
 FxSqrtLinkFnData data; FxNameArray unk30;
 virtual ~FxSqrtLinkFn();
};
// Destroys the link function and releases its allocated data.
// FUNCTION: 0x00A110A0
FxSqrtLinkFn::~FxSqrtLinkFn() { }
} }
