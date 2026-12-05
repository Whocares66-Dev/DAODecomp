#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>
#include <stdlib.h>

namespace NXU
{
const char *EnumToString(NxSphericalJointFlag value);
}

// From src/ThirdParty_PhysX/0x00597CF0_FUN_00597CF0.cpp
// FUNCTION: 0x00597CF0 NxTriangleMeshShapeDesc::isValid
bool Emit_NxTriangleMeshShapeDesc()
{
    NxTriangleMeshShapeDesc desc;
    return desc.isValid();
}

// Validates the joint descriptor and its actor and frame parameters.
// From src/ThirdParty_PhysX/0x00830ED0_FUN_00830ED0.cpp
// FUNCTION: 0x00830ED0 NxPointInPlaneJointDesc::isValid
bool Emit_NxPointInPlaneJointDesc()
{
    NxPointInPlaneJointDesc desc;
    return desc.isValid();
}

struct GlobalContext
{
    void *data;
    unsigned int count;
    unsigned int capacity;
    __declspec(noinline) void Invoke();
};
GlobalContext DAT_00C3EC3C;

// From src/ThirdParty_PhysX/0x00AD8FB0_FUN_00AD8FB0.cpp
// FUNCTION: 0x00AD8FB0
void FUN_00AD8FB0()
{
    DAT_00C3EC3C.Invoke();
}

void GlobalContext::Invoke()
{
    if (data != 0)
        free(data);
    count = 0;
    capacity = 0;
    data = 0;
}

namespace ECMemory
{
void __cdecl Free(void *p);
}
void *DAT_00C3EC64 = 0;
int DAT_00C3EC58 = 0;

// From src/ThirdParty_PhysX/0x00AD8FE0_FUN_00AD8FE0.cpp
// FUNCTION: 0x00AD8FE0
void FUN_00AD8FE0()
{
    if (DAT_00C3EC64 != &DAT_00C3EC58)
    {
        ECMemory::Free(DAT_00C3EC64);
    }
}
