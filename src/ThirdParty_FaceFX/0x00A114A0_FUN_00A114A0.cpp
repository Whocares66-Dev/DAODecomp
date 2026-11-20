struct FxName;
void __fastcall FUN_00A0CCF0(FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxArrayNames { FxName* p; int capacity; int count; ~FxArrayNames() { FUN_00A0CCF0(&p); } };
struct FxArray { void* p; int capacity; int count; ~FxArray() { FxFree(p, capacity); p = 0; count = 0; capacity = 0; } };
class FxLinkFn { public: virtual ~FxLinkFn(); int pad[8]; };
class FxCorrectiveLinkFn : public FxLinkFn { public: FxArray array; FxArrayNames names; virtual ~FxCorrectiveLinkFn(); };
// Destroys the name and allocation arrays and then the link function base.
// FUNCTION: 0x00A114A0
FxCorrectiveLinkFn::~FxCorrectiveLinkFn() {}
} }
