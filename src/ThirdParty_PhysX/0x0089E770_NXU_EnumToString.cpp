namespace NXU
{
char *EnumToString(int value);
}

// FUNCTION: 0x0089E770 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_FE_CONSTANT_PRESSURE";
        break;
    case 2:
        return "NX_FE_CONSTANT_FLOW_RATE";
    }
    return result;
}
