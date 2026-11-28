#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E290_NXU_EnumToString.cpp
// FUNCTION: 0x0089E290 NXU::EnumToString
const char *NXU::EnumToString(NxJointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_JF_COLLISION_ENABLED";
        break;
    case 2:
        return "NX_JF_VISUALIZATION";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E2B0_NXU_EnumToString.cpp
// FUNCTION: 0x0089E2B0 NXU::EnumToString
const char *NXU::EnumToString(NxD6JointMotion value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_D6JOINT_MOTION_LOCKED";
        break;
    case 1:
        return "NX_D6JOINT_MOTION_LIMITED";
    case 2:
        return "NX_D6JOINT_MOTION_FREE";
    }
    return result;
}

#include <string.h>

// From src/ThirdParty_PhysX/0x0089E2E0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089E2E0 NXU::StringToEnum
bool NXU::StringToEnum(const char *value, NxD6JointMotion &result)
{
    bool matched = false;
    if (value != 0)
    {
        if (_stricmp(value, "NX_D6JOINT_MOTION_LOCKED") == 0)
        {
            result = static_cast<NxD6JointMotion>(0);
            matched = true;
        }
        else if (_stricmp(value, "NX_D6JOINT_MOTION_LIMITED") == 0)
        {
            result = static_cast<NxD6JointMotion>(1);
            matched = true;
        }
        else if (_stricmp(value, "NX_D6JOINT_MOTION_FREE") == 0)
        {
            result = static_cast<NxD6JointMotion>(2);
            matched = true;
        }
    }
    return matched;
}

// From src/ThirdParty_PhysX/0x0089E480_NXU_EnumToString.cpp
// FUNCTION: 0x0089E480 NXU::EnumToString
const char *NXU::EnumToString(NxRevoluteJointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_RJF_LIMIT_ENABLED";
        break;
    case 2:
        return "NX_RJF_MOTOR_ENABLED";
    case 4:
        return "NX_RJF_SPRING_ENABLED";
    }
    return result;
}
