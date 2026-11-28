namespace NXU
{
char *EnumToString(int value);
}

// FUNCTION: 0x0089DBB0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_CM_AVERAGE";
    case 1:
        return "NX_CM_MIN";
    case 2:
        return "NX_CM_MULTIPLY";
    case 3:
        result = "NX_CM_MAX";
    }
    return result;
}
