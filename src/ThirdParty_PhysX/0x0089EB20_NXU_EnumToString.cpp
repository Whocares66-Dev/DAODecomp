namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089EB20 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_FF_TYPE_DUMMY_0";
    case 1:
        return "NX_FF_TYPE_DUMMY_1";
    case 2:
        return "NX_FF_TYPE_GRAVITATIONAL";
    case 3:
        return "NX_FF_TYPE_OTHER";
    case 4:
        result = "NX_FF_TYPE_NO_INTERACTION";
        break;
    }
    return result;
}
