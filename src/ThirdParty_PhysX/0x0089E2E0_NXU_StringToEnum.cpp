#include <string.h>
namespace NXU
{
char StringToEnum(char *, int *);
}

// FUNCTION: 0x0089E2E0 NXU::StringToEnum
char NXU::StringToEnum(char *value, int *result)
{
    char matched = 0;
    if (value != 0)
    {
        if (_stricmp(value, "NX_D6JOINT_MOTION_LOCKED") == 0)
        {
            *result = 0;
            matched = 1;
        }
        else if (_stricmp(value, "NX_D6JOINT_MOTION_LIMITED") == 0)
        {
            *result = 1;
            matched = 1;
        }
        else if (_stricmp(value, "NX_D6JOINT_MOTION_FREE") == 0)
        {
            *result = 2;
            matched = 1;
        }
    }
    return matched;
}
