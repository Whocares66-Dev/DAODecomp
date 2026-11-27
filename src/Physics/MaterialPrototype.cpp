#include "Physics/MaterialPrototype.h"

#include <stddef.h>
namespace {
typedef Physics::MaterialPrototype StdLayoutClass0;
typedef char StdOffset0_unk0[offsetof(StdLayoutClass0, unk0) == 0x0 ? 1 : -1];
typedef char StdOffset0_unk4[offsetof(StdLayoutClass0, unk4) == 0x4 ? 1 : -1];
typedef char StdOffset0_unk8[offsetof(StdLayoutClass0, unk8) == 0x8 ? 1 : -1];
typedef char StdOffset0_unkC[offsetof(StdLayoutClass0, unkC) == 0xC ? 1 : -1];
typedef char
    StdOffset0_unk10[offsetof(StdLayoutClass0, unk10) == 0x10 ? 1 : -1];
typedef char
    StdOffset0_pad_0014[offsetof(StdLayoutClass0, pad_0014) == 0x14 ? 1 : -1];
typedef char
    StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
typedef char
    StdOffset0_unk24[offsetof(StdLayoutClass0, unk24) == 0x24 ? 1 : -1];
typedef char
    StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];
typedef char
    StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char
    StdOffset0_unk30[offsetof(StdLayoutClass0, unk30) == 0x30 ? 1 : -1];
typedef char
    StdOffset0_unk34[offsetof(StdLayoutClass0, unk34) == 0x34 ? 1 : -1];
typedef char
    StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x3C ? 1 : -1];
} // namespace

// From src/Physics/0x0081CCE0_Physics_MaterialPrototype_IsAnisotropic.cpp
// FUNCTION: 0x0081CCE0
int Physics::MaterialPrototype::IsAnisotropic() { return unk30 & 1; }

// From src/Physics/0x0081CCF0_Physics_MaterialPrototype_MaterialPrototype.cpp
// FUNCTION: 0x0081CCF0
Physics::MaterialPrototype::MaterialPrototype()
    : unk0(0.0f), unk4(0.0f), unk8(0.0f), unkC(0.0f), unk10(0.0f), unk20(1.0f),
      unk24(0.0f), unk28(0.0f), unk38(InitInts()) {
  name.Assign(L"BADNAME");
}
