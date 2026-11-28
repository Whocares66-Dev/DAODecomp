#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#pragma include_alias(                                                                                                 \
    "NXU_tinyxml.h",                                                                                                   \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_tinyxml.h")
#include "NXU_tinyxml.h"

// FUNCTION: 0x008D61D0
void NXU::TiXmlUnknown::CopyTo(TiXmlUnknown *target) const
{
    TiXmlNode::CopyTo(target);
}
