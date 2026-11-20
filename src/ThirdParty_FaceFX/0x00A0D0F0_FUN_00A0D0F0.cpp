namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxObject { public: virtual ~FxObject(); };
class FxNamedObject : public FxObject { char pad[8]; public: virtual ~FxNamedObject(); };
}}
void __fastcall FUN_00A140E0(void*);
void __fastcall FUN_00A0CCF0(void*);
struct ArrayA { char pad[28]; ~ArrayA() { FUN_00A140E0(this); } };
struct ArrayB { char pad[12]; ~ArrayB() { FUN_00A0CCF0(this); } };
struct ArrayC { void* data; unsigned size; unsigned count; ~ArrayC() { OC3Ent::Face::FxFree(data, size); data=0; count=0; size=0; } };
namespace OC3Ent { namespace Face {
class FxAnim : public FxNamedObject { ArrayA a; ArrayB b; ArrayC c, d; public: virtual ~FxAnim(); };
}}
// Destroys the animation and its owned arrays.
// FUNCTION: 0x00A0D0F0
OC3Ent::Face::FxAnim::~FxAnim() {}
