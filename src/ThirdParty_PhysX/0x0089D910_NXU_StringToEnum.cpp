#include <string.h>
namespace NXU { char StringToEnum(char*, int*); }

// FUNCTION: 0x0089D910 NXU::StringToEnum
char NXU::StringToEnum(char* value, int* result) {
    char matched = 0;
    if (value != 0) {
        if (_stricmp(value, "NX_TIMESTEP_FIXED") == 0) {
            *result = 0;
            matched = 1;
        } else if (_stricmp(value, "NX_TIMESTEP_VARIABLE") == 0) {
            *result = 1;
            matched = 1;
        }
    }
    return matched;
}
