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

// Base virtual destructor of PhysX NxEffectorDesc: restores vftable pointer and
// returns.
namespace
{
struct NxEffectorDescInstantiator : public NxEffectorDesc
{
    NxEffectorDescInstantiator() : NxEffectorDesc(NX_EFFECTOR_SPRING_AND_DAMPER)
    {
    }
};
} // namespace

// From src/ThirdParty_PhysX/0x00837760_FUN_00837760.cpp
// FUNCTION: 0x00837760 NxEffectorDesc::~NxEffectorDesc
void Instantiate_NxEffectorDesc(NxEffectorDesc *p)
{
    NxEffectorDescInstantiator dummy;
    (void)dummy;
    p->~NxEffectorDesc();
}

#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E430_NXU_EnumToString.cpp
// FUNCTION: 0x0089E430 NXU::EnumToString
const char *NXU::EnumToString(NxD6JointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_D6JOINT_SLERP_DRIVE";
        break;
    case 2:
        return "NX_D6JOINT_GEAR_ENABLED";
    }
    return result;
}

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
