namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E450 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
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
