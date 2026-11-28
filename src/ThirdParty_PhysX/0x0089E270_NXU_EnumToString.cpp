namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E270 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_MESH_SMOOTH_SPHERE_COLLISIONS";
        break;
    case 2:
        result = "NX_MESH_DOUBLE_SIDED";
        break;
    }
    return result;
}
