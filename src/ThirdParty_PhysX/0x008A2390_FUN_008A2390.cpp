#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#pragma include_alias(                                                                                                 \
    "NXU_schema.h",                                                                                                    \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_schema.h")
#pragma include_alias(                                                                                                 \
    "NXU_customcopy.h",                                                                                                \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_customcopy.h")
#include "NXU_schema.h"
#include "NXU_customcopy.h"

// FUNCTION: 0x008A2390
void NXU::NxFixedJointDesc::copyTo(::NxFixedJointDesc &desc, CustomCopy &cc)
{
    NxJointDesc::copyTo(desc, cc);
}
