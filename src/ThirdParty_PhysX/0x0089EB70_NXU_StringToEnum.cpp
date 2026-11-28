#include <string.h>
namespace NXU
{
bool StringToEnum(char *name, int *value);
}
// FUNCTION: 0x0089EB70
bool NXU::StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_FF_TYPE_DUMMY_0"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_DUMMY_1"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_GRAVITATIONAL"))
        {
            *value = 2;
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_OTHER"))
        {
            *value = 3;
            result = true;
        }
        else if (!_stricmp(name, "NX_FF_TYPE_NO_INTERACTION"))
        {
            *value = 4;
            result = true;
        }
    }
    return result;
}
