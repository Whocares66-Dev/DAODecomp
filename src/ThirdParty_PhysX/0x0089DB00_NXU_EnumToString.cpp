namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089DB00
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_SF_DISABLE_SSE";
    case 2:
        return "NX_SF_DISABLE_COLLISIONS";
    case 4:
        return "NX_SF_SIMULATE_SEPARATE_THREAD";
    case 8:
        return "NX_SF_ENABLE_MULTITHREAD";
    case 16:
        return "NX_SF_ENABLE_ACTIVETRANSFORMS";
    case 32:
        return "NX_SF_RESTRICTED_SCENE";
    case 64:
        return "NX_SF_DISABLE_SCENE_MUTEX";
    case 128:
        return "NX_SF_FORCE_CONE_FRICTION";
    case 256:
        return "NX_SF_SEQUENTIAL_PRIMARY";
    case 512:
        result = "NX_SF_FLUID_PERFORMANCE_HINT";
        break;
    }
    return result;
}
