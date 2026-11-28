#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxSphericalJointFlag value);
}
// From src/ThirdParty_PhysX/0x0089E4B0_NXU_EnumToString.cpp
// FUNCTION: 0x0089E4B0 NXU::EnumToString
const char *NXU::EnumToString(NxSphericalJointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_SJF_TWIST_LIMIT_ENABLED";
    case 2:
        return "NX_SJF_SWING_LIMIT_ENABLED";
    case 4:
        return "NX_SJF_TWIST_SPRING_ENABLED";
    case 8:
        return "NX_SJF_SWING_SPRING_ENABLED";
    case 16:
        return "NX_SJF_JOINT_SPRING_ENABLED";
    case 32:
        result = "NX_SJF_PERPENDICULAR_DIR_CONSTRAINTS";
        break;
    }
    return result;
}

struct GlobalContext
{
    void Invoke();
};
extern GlobalContext DAT_00C3EC3C;

// From src/ThirdParty_PhysX/0x00AD8FB0_FUN_00AD8FB0.cpp
// FUNCTION: 0x00AD8FB0
void FUN_00AD8FB0()
{
    DAT_00C3EC3C.Invoke();
}
