#include "Physics/MaterialPrototype.h"

#include <stddef.h>
namespace
{
typedef Physics::MaterialPrototype StdLayoutClass0;
typedef char StdOffset0_dynamicFriction[offsetof(StdLayoutClass0, dynamicFriction) == 0x0 ? 1 : -1];
typedef char StdOffset0_staticFriction[offsetof(StdLayoutClass0, staticFriction) == 0x4 ? 1 : -1];
typedef char StdOffset0_restitution[offsetof(StdLayoutClass0, restitution) == 0x8 ? 1 : -1];
typedef char StdOffset0_dynamicFrictionV[offsetof(StdLayoutClass0, dynamicFrictionV) == 0xC ? 1 : -1];
typedef char StdOffset0_staticFrictionV[offsetof(StdLayoutClass0, staticFrictionV) == 0x10 ? 1 : -1];
typedef char StdOffset0_pad_0014[offsetof(StdLayoutClass0, pad_0014) == 0x14 ? 1 : -1];
typedef char StdOffset0_anisotropyDirection[offsetof(StdLayoutClass0, anisotropyDirection) == 0x20 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_materialFlags[offsetof(StdLayoutClass0, materialFlags) == 0x30 ? 1 : -1];
typedef char StdOffset0_frictionCombineMode[offsetof(StdLayoutClass0, frictionCombineMode) == 0x34 ? 1 : -1];
typedef char StdOffset0_restitutionCombineMode[offsetof(StdLayoutClass0, restitutionCombineMode) == 0x38 ? 1 : -1];
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x3C ? 1 : -1];
} // namespace

// From src/Physics/0x0081CCE0_Physics_MaterialPrototype_IsAnisotropic.cpp
// FUNCTION: 0x0081CCE0
int Physics::MaterialPrototype::IsAnisotropic()
{
    return materialFlags & 1;
}

// From src/Physics/0x0081CCF0_Physics_MaterialPrototype_MaterialPrototype.cpp
// FUNCTION: 0x0081CCF0
Physics::MaterialPrototype::MaterialPrototype()
    : dynamicFriction(0.0f), staticFriction(0.0f), restitution(0.0f), dynamicFrictionV(0.0f), staticFrictionV(0.0f),
      anisotropyDirection(1.0f, 0.0f, 0.0f), restitutionCombineMode(InitInts())
{
    name.Assign(L"BADNAME");
}
