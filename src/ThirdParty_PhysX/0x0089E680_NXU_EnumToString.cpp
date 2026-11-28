// Candidate for 0x0089E680 NXU::EnumToString. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace NXU
{
char *EnumToString(int value);
}

// FUNCTION: 0x0089E680 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_FF_VISUALIZATION";
    case 2:
        return "NX_FF_DISABLE_GRAVITY";
    case 4:
        return "NX_FF_COLLISION_TWOWAY";
    case 8:
        return "NX_FF_ENABLED";
    case 0x10:
        return "NX_FF_HARDWARE";
    case 0x20:
        return "NX_FF_PRIORITY_MODE";
    case 0x40:
        return "NX_FF_PROJECT_TO_PLANE";
    case 0x80:
        result = "NX_FF_FORCE_STRICT_COOKING_FORMAT";
        break;
    }
    return result;
}
