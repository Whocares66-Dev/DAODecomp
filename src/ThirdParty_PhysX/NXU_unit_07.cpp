#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E360_NXU_EnumToString.cpp
// FUNCTION: 0x0089E360 NXU::EnumToString
const char *NXU::EnumToString(NxD6JointDriveType value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_D6JOINT_DRIVE_POSITION";
    case 2:
        result = "NX_D6JOINT_DRIVE_VELOCITY";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E380_NXU_EnumToString.cpp
// FUNCTION: 0x0089E380 NXU::EnumToString
const char *NXU::EnumToString(NxJointProjectionMode value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_JPM_NONE";
        break;
    case 1:
        return "NX_JPM_POINT_MINDIST";
    case 2:
        return "NX_JPM_LINEAR_MINDIST";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E630_NXU_EnumToString.cpp
// FUNCTION: 0x0089E630 NXU::EnumToString
const char *NXU::EnumToString(NxFluidSimulationMethod value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_F_SPH";
        break;
    case 2:
        result = "NX_F_NO_PARTICLE_INTERACTION";
        break;
    case 4:
        result = "NX_F_MIXED_MODE";
        break;
    }
    return result;
}
