namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E630 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_F_SPH";
        break;
    case 2:
        result = "NX_F_NO_PARTICLE_INTERACTION";
        break;
    case 4:
        result = "NX_F_MIXED_MODE";
        break;
    }
    return result;
}
