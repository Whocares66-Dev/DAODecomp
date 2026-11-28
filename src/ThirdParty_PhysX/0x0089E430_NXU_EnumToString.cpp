namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E430 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
