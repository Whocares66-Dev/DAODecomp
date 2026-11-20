struct FxName;
void __fastcall FUN_00A0CCF0(FxName**);
namespace OC3Ent { namespace Face {
void FxFree(void*, int);
struct FxLinkFn { virtual ~FxLinkFn(); int pad[8]; };
struct FxArray { void* data; int capacity; int size; ~FxArray() { FxFree(data, capacity); data = 0; size = 0; capacity = 0; } };
struct FxNames { FxName* data; int capacity; int size; ~FxNames() { FUN_00A0CCF0(&data); } };
struct FxLinearLinkFn : FxLinkFn { FxArray array; FxNames names; virtual ~FxLinearLinkFn(); };
// Destroys the linear link function and its arrays.
// FUNCTION: 0x00A10E50
FxLinearLinkFn::~FxLinearLinkFn() {}
} }
