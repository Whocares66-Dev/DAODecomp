#include <intrin.h>
namespace Physics { struct MemoryReadStream { int pad[2]; void vfunction8(const char*); }; }
struct Stub { void NoOp_4(const char*); };
struct FeslBase {
 virtual void f();
 int unk04, unk08, unk0C;
 Physics::MemoryReadStream unk10;
 unsigned char unk18;
 char pad19[0x1f];
 int unk38;
 FeslBase() { _ReadWriteBarrier(); unk04=0; unk08=0; unk0C=0; unk10.vfunction8("EASTL vector"); ((Stub*)&unk10)->NoOp_4("EASTL vector_map"); unk18=0; unk38=0; }
};
struct FeslDerived : FeslBase {
 int unk3C, unk40, unk44, unk48;
 Physics::MemoryReadStream unk4C;
 FeslDerived();
 virtual void f();
};
// Initializes the base and embedded vector map.
// FUNCTION: 0x0043C330
FeslDerived::FeslDerived() { _ReadWriteBarrier(); unk40=0; unk44=0; unk48=0; unk4C.vfunction8("EASTL vector"); ((Stub*)&unk4C)->NoOp_4("EASTL vector_map"); unk3C=0; }


