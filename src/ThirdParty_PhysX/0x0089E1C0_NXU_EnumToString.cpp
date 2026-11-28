namespace NXU
{
char *EnumToString(int value);
}
// FUNCTION: 0x0089E1C0 NXU::EnumToString
char *NXU::EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_MESH_PAGING_MANUAL";
    case 1:
        return "NX_MESH_PAGING_FALLBACK";
    case 2:
        result = "NX_MESH_PAGING_AUTO";
        break;
    }
    return result;
}
