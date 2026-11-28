#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089D9F0_NXU_EnumToString.cpp
// FUNCTION: 0x0089D9F0 NXU::EnumToString
const char *NXU::EnumToString(NxThreadPriority value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_TP_HIGH";
    case 1:
        return "NX_TP_ABOVE_NORMAL";
    case 2:
        return "NX_TP_NORMAL";
    case 3:
        return "NX_TP_BELOW_NORMAL";
    case 4:
        result = "NX_TP_LOW";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089DB00_NXU_EnumToString.cpp
// FUNCTION: 0x0089DB00
const char *NXU::EnumToString(NxSceneFlags value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_SF_DISABLE_SSE";
    case 2:
        return "NX_SF_DISABLE_COLLISIONS";
    case 4:
        return "NX_SF_SIMULATE_SEPARATE_THREAD";
    case 8:
        return "NX_SF_ENABLE_MULTITHREAD";
    case 16:
        return "NX_SF_ENABLE_ACTIVETRANSFORMS";
    case 32:
        return "NX_SF_RESTRICTED_SCENE";
    case 64:
        return "NX_SF_DISABLE_SCENE_MUTEX";
    case 128:
        return "NX_SF_FORCE_CONE_FRICTION";
    case 256:
        return "NX_SF_SEQUENTIAL_PRIMARY";
    case 512:
        result = "NX_SF_FLUID_PERFORMANCE_HINT";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089DBB0_NXU_EnumToString.cpp
// FUNCTION: 0x0089DBB0 NXU::EnumToString
const char *NXU::EnumToString(NxCombineMode value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_CM_AVERAGE";
    case 1:
        return "NX_CM_MIN";
    case 2:
        return "NX_CM_MULTIPLY";
    case 3:
        result = "NX_CM_MAX";
    }
    return result;
}

namespace NXU
{
// From src/ThirdParty_PhysX/0x0089E0F0_NXU_EnumToString.cpp
// FUNCTION: 0x0089E0F0 NXU::EnumToString
const char *EnumToString(NxCapsuleShapeFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_SWEPT_SHAPE";
        break;
    }
    return result;
}
} // namespace NXU

// From src/ThirdParty_PhysX/0x0089E1C0_NXU_EnumToString.cpp
// FUNCTION: 0x0089E1C0 NXU::EnumToString
const char *NXU::EnumToString(NxMeshPagingMode value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_MESH_PAGING_MANUAL";
    case 1:
        return "NX_MESH_PAGING_FALLBACK";
    case 2:
        result = "NX_MESH_PAGING_AUTO";
        break;
    }
    return result;
}

#include <string.h>
// From src/ThirdParty_PhysX/0x0089E1F0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089E1F0
bool NXU::StringToEnum(const char *name, NxMeshPagingMode &value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_MESH_PAGING_MANUAL"))
        {
            value = static_cast<NxMeshPagingMode>(0);
            result = true;
        }
        else if (!_stricmp(name, "NX_MESH_PAGING_FALLBACK"))
        {
            value = static_cast<NxMeshPagingMode>(1);
            result = true;
        }
        else if (!_stricmp(name, "NX_MESH_PAGING_AUTO"))
        {
            value = static_cast<NxMeshPagingMode>(2);
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E270_NXU_EnumToString.cpp
// FUNCTION: 0x0089E270 NXU::EnumToString
const char *NXU::EnumToString(NxMeshShapeFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_MESH_SMOOTH_SPHERE_COLLISIONS";
        break;
    case 2:
        result = "NX_MESH_DOUBLE_SIDED";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E3B0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089E3B0
bool NXU::StringToEnum(const char *name, NxJointProjectionMode &value)
{
    bool result = false;
    if (name)
    {
        if (_stricmp(name, "NX_JPM_NONE") == 0)
        {
            value = static_cast<NxJointProjectionMode>(0);
            result = true;
        }
        else if (_stricmp(name, "NX_JPM_POINT_MINDIST") == 0)
        {
            value = static_cast<NxJointProjectionMode>(1);
            result = true;
        }
        else if (_stricmp(name, "NX_JPM_LINEAR_MINDIST") == 0)
        {
            value = static_cast<NxJointProjectionMode>(2);
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089E450_NXU_EnumToString.cpp
// FUNCTION: 0x0089E450 NXU::EnumToString
const char *NXU::EnumToString(NxDistanceJointFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_DJF_MAX_DISTANCE_ENABLED";
        break;
    case 2:
        return "NX_DJF_MIN_DISTANCE_ENABLED";
    case 4:
        return "NX_DJF_SPRING_ENABLED";
    }
    return result;
}
