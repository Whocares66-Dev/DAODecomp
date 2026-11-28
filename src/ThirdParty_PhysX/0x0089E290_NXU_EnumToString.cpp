namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E290 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_JF_COLLISION_ENABLED";
        break;
    case 2:
        return "NX_JF_VISUALIZATION";
    }
    return result;
}
