namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089DEA0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_COMPARTMENT_SW_RIGIDBODY";
    case 2:
        return "NX_COMPARTMENT_HW_RIGIDBODY";
    case 4:
        return "NX_COMPARTMENT_SW_FLUID";
    case 8:
        return "NX_COMPARTMENT_HW_FLUID";
    case 0x10:
        return "NX_COMPARTMENT_SW_CLOTH";
    case 0x20:
        return "NX_COMPARTMENT_HW_CLOTH";
    case 0x40:
        return "NX_COMPARTMENT_SW_SOFTBODY";
    case 0x80:
        result = "NX_COMPARTMENT_HW_SOFTBODY";
        break;
    }
    return result;
}
