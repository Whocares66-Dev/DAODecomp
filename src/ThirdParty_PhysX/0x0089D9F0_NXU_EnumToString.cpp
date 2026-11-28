namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089D9F0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_TP_HIGH";
    case 1:
        return "NX_TP_ABOVE_NORMAL";
    case 2:
        return "NX_TP_NORMAL";
    case 3:
        return "NX_TP_BELOW_NORMAL";
    case 4:
        result = "NX_TP_LOW";
        break;
    }
    return result;
}
