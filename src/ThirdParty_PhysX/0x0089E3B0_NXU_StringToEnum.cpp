#include <string.h>
namespace NXU
{
bool StringToEnum(char *name, int *value);
}
// FUNCTION: 0x0089E3B0
bool NXU::StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (_stricmp(name, "NX_JPM_NONE") == 0)
        {
            *value = 0;
            result = true;
        }
        else if (_stricmp(name, "NX_JPM_POINT_MINDIST") == 0)
        {
            *value = 1;
            result = true;
        }
        else if (_stricmp(name, "NX_JPM_LINEAR_MINDIST") == 0)
        {
            *value = 2;
            result = true;
        }
    }
    return result;
}
