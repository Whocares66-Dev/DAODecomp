namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E110 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_WF_WHEEL_AXIS_CONTACT_NORMAL";
    case 2:
        return "NX_WF_INPUT_LAT_SLIPVELOCITY";
    case 4:
        return "NX_WF_INPUT_LNG_SLIPVELOCITY";
    case 8:
        return "NX_WF_UNSCALED_SPRING_BEHAVIOR";
    case 0x10:
        return "NX_WF_AXLE_SPEED_OVERRIDE";
    case 0x20:
        return "NX_WF_EMULATE_LEGACY_WHEEL";
    case 0x40:
        result = "NX_WF_CLAMPED_FRICTION";
    }
    return result;
}
