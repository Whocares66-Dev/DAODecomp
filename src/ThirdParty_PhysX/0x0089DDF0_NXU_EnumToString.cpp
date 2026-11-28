namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089DDF0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_AF_DISABLE_COLLISION";
    case 2:
        return "NX_AF_DISABLE_RESPONSE";
    case 4:
        return "NX_AF_LOCK_COM";
    case 8:
        return "NX_AF_FLUID_DISABLE_COLLISION";
    case 16:
        return "NX_AF_CONTACT_MODIFICATION";
    case 32:
        return "NX_AF_FORCE_CONE_FRICTION";
    case 64:
        result = "NX_AF_USER_ACTOR_PAIR_FILTERING";
        break;
    }
    return result;
}
