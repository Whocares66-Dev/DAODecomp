namespace NXU
{
char *EnumToString(int value);
}

// FUNCTION: 0x0089EF50 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_SOFTBODY_ATTACHMENT_TWOWAY";
        break;
    case 2:
        return "NX_SOFTBODY_ATTACHMENT_TEARABLE";
    }
    return result;
}
