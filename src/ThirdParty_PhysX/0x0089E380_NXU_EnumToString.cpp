namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E380 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_JPM_NONE";
        break;
    case 1:
        return "NX_JPM_POINT_MINDIST";
    case 2:
        return "NX_JPM_LINEAR_MINDIST";
    }
    return result;
}
