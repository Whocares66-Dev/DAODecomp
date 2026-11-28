#include <string.h>
namespace NXU
{
char StringToEnum(char *, int *);
}

// FUNCTION: 0x0089EA80 NXU::StringToEnum
char NXU::StringToEnum(char *value, int *result)
{
    char matched = 0;
    if (value != 0)
    {
        if (_stricmp(value, "NX_FFC_CARTESIAN") == 0)
        {
            *result = 0;
            matched = 1;
        }
        else if (_stricmp(value, "NX_FFC_SPHERICAL") == 0)
        {
            *result = 1;
            matched = 1;
        }
        else if (_stricmp(value, "NX_FFC_CYLINDRICAL") == 0)
        {
            *result = 2;
            matched = 1;
        }
        else if (_stricmp(value, "NX_FFC_TOROIDAL") == 0)
        {
            *result = 3;
            matched = 1;
        }
    }
    return matched;
}
