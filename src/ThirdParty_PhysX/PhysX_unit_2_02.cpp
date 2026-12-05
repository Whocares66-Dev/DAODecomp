#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>
#include <NxController.h>
#include <NxBoxController.h>
#include <NxCapsuleController.h>

namespace NXU
{
const char *EnumToString(NxFluidFlag value);
const char *EnumToString(NxFluidCollisionMethod value);
} // namespace NXU

// Resets the controller descriptor to SDK defaults.
// From src/ThirdParty_PhysX/0x00820EA0_FUN_00820EA0.cpp
// FUNCTION: 0x00820EA0 NxControllerDesc::setToDefault
bool Emit_NxBoxControllerDesc()
{
    NxBoxControllerDesc desc;
    return desc.isValid();
}

// Resets the capsule controller descriptor to its defaults.
// From src/ThirdParty_PhysX/0x00820F10_FUN_00820F10.cpp
// FUNCTION: 0x00820F10 NxCapsuleControllerDesc::setToDefault
bool Emit_NxCapsuleControllerDesc()
{
    NxCapsuleControllerDesc desc;
    return desc.isValid();
}
