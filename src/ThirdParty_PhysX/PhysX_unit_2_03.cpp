#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxFluidCollisionMethod value);
}

#ifndef WIN32
#define WIN32
#endif
#include <NxController.h>
#include <NxBoxController.h>
// Resets the controller descriptor to SDK defaults.
// From src/ThirdParty_PhysX/0x00820EA0_FUN_00820EA0.cpp
// FUNCTION: 0x00820EA0 NxControllerDesc::setToDefault
NxBoxControllerDesc controllerDesc;
