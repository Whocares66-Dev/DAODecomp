#include <string.h>
namespace NXU
{
bool StringToEnum(char *name, int *value);
}
// FUNCTION: 0x0089E1F0
bool NXU::StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_MESH_PAGING_MANUAL"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_MESH_PAGING_FALLBACK"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_MESH_PAGING_AUTO"))
        {
            *value = 2;
            result = true;
        }
    }
    return result;
}
