namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E360 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
