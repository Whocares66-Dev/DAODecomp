namespace NXU
{
char *EnumToString(int value);
}

// FUNCTION: 0x0089EA40 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_FFC_CARTESIAN";
    case 1:
        return "NX_FFC_SPHERICAL";
    case 2:
        return "NX_FFC_CYLINDRICAL";
    case 3:
        result = "NX_FFC_TOROIDAL";
    }
    return result;
}
