namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E2B0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
