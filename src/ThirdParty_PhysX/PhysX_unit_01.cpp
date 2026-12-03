#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
// From src/ThirdParty_PhysX/0x00597CF0_FUN_00597CF0.cpp
// FUNCTION: 0x00597CF0 NxTriangleMeshShapeDesc::isValid
NxTriangleMeshShapeDesc instance;

// Validates the joint descriptor and its actor and frame parameters.
// From src/ThirdParty_PhysX/0x00830ED0_FUN_00830ED0.cpp
// FUNCTION: 0x00830ED0 NxPointInPlaneJointDesc::isValid
NxPointInPlaneJointDesc jointDescriptor;

#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace ECMemory
{
void __cdecl Free(void *p);
}
extern void *DAT_00C3EC64;
extern int DAT_00C3EC58;

// From src/ThirdParty_PhysX/0x00AD8FE0_FUN_00AD8FE0.cpp
// FUNCTION: 0x00AD8FE0
void FUN_00AD8FE0()
{
    if (DAT_00C3EC64 != &DAT_00C3EC58)
    {
        ECMemory::Free(DAT_00C3EC64);
    }
}
