#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#pragma include_alias(                                                                                                 \
    "NXU_schema.h",                                                                                                    \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_schema.h")
#pragma include_alias(                                                                                                 \
    "NXU_SchemaStream.h",                                                                                              \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_SchemaStream.h")
#include "NXU_schema.h"
#include "NXU_SchemaStream.h"

// FUNCTION: 0x008B7950
void NXU::SchemaStream::write(const char *mem, NxU32 size)
{
    writeMem(mem, size);
}
