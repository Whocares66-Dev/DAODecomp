namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E660 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_F_STATIC";
        break;
    case 2:
        return "NX_F_DYNAMIC";
    }
    return result;
}
