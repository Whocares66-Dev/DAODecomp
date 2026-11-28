namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089DC90 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_MF_ANISOTROPIC";
    case 2:
        return "NX_MF_DUMMY1";
    case 4:
        return "NX_MF_DUMMY2";
    case 8:
        return "NX_MF_DUMMY3";
    case 16:
        return "NX_MF_DISABLE_FRICTION";
    case 32:
        result = "NX_MF_DISABLE_STRONG_FRICTION";
        break;
    }
    return result;
}
