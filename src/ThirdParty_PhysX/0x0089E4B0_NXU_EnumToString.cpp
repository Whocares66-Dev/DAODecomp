namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E4B0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
