namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E480 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
