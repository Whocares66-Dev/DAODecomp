#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>
#include <NxCapsuleController.h>

// Candidate for 0x0089E680 NXU::EnumToString. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace NXU
{
const char *EnumToString(NxFluidFlag value);
}

#ifndef WIN32
#define WIN32
#endif
// Resets the capsule controller descriptor to its defaults.
// From src/ThirdParty_PhysX/0x00820F10_FUN_00820F10.cpp
// FUNCTION: 0x00820F10 NxCapsuleControllerDesc::setToDefault
void force()
{
    NxCapsuleControllerDesc d;
}
