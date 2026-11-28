#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E770_NXU_EnumToString.cpp
// FUNCTION: 0x0089E770 NXU::EnumToString
const char *NXU::EnumToString(NxEmitterType value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_FE_CONSTANT_PRESSURE";
        break;
    case 2:
        return "NX_FE_CONSTANT_FLOW_RATE";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089EA40_NXU_EnumToString.cpp
// FUNCTION: 0x0089EA40 NXU::EnumToString
const char *NXU::EnumToString(NxForceFieldCoordinates value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_FFC_CARTESIAN";
    case 1:
        return "NX_FFC_SPHERICAL";
    case 2:
        return "NX_FFC_CYLINDRICAL";
    case 3:
        result = "NX_FFC_TOROIDAL";
    }
    return result;
}

#include <string.h>

// From src/ThirdParty_PhysX/0x0089EA80_NXU_StringToEnum.cpp
// FUNCTION: 0x0089EA80 NXU::StringToEnum
bool NXU::StringToEnum(const char *value, NxForceFieldCoordinates &result)
{
    bool matched = false;
    if (value != 0)
    {
        if (_stricmp(value, "NX_FFC_CARTESIAN") == 0)
        {
            result = static_cast<NxForceFieldCoordinates>(0);
            matched = true;
        }
        else if (_stricmp(value, "NX_FFC_SPHERICAL") == 0)
        {
            result = static_cast<NxForceFieldCoordinates>(1);
            matched = true;
        }
        else if (_stricmp(value, "NX_FFC_CYLINDRICAL") == 0)
        {
            result = static_cast<NxForceFieldCoordinates>(2);
            matched = true;
        }
        else if (_stricmp(value, "NX_FFC_TOROIDAL") == 0)
        {
            result = static_cast<NxForceFieldCoordinates>(3);
            matched = true;
        }
    }
    return matched;
}

// From src/ThirdParty_PhysX/0x0089EB20_NXU_EnumToString.cpp
// FUNCTION: 0x0089EB20 NXU::EnumToString
const char *NXU::EnumToString(NxForceFieldType value)
{
    const char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_FF_TYPE_DUMMY_0";
    case 1:
        return "NX_FF_TYPE_DUMMY_1";
    case 2:
        return "NX_FF_TYPE_GRAVITATIONAL";
    case 3:
        return "NX_FF_TYPE_OTHER";
    case 4:
        result = "NX_FF_TYPE_NO_INTERACTION";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089EB70_NXU_StringToEnum.cpp
// FUNCTION: 0x0089EB70
bool NXU::StringToEnum(const char *name, NxForceFieldType &value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_FF_TYPE_DUMMY_0"))
        {
            value = static_cast<NxForceFieldType>(0);
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_DUMMY_1"))
        {
            value = static_cast<NxForceFieldType>(1);
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_GRAVITATIONAL"))
        {
            value = static_cast<NxForceFieldType>(2);
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_OTHER"))
        {
            value = static_cast<NxForceFieldType>(3);
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_NO_INTERACTION"))
        {
            value = static_cast<NxForceFieldType>(4);
            result = true;
        }
    }
    return result;
}

namespace NXU
{
// From src/ThirdParty_PhysX/0x0089EDC0_NXU_EnumToString.cpp
// FUNCTION: 0x0089EDC0 NXU::EnumToString
const char *EnumToString(NxForceFieldShapeGroupFlags value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_FFSG_EXCLUDE_GROUP";
        break;
    }
    return result;
}
} // namespace NXU
