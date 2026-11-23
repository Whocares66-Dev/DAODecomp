#include <string.h>
namespace NXU { bool StringToEnum(char* name, int* value); }
// FUNCTION: 0x0089DA40
bool NXU::StringToEnum(char* name, int* value) {
    bool result = false;
    if (name) {
        if (!_stricmp(name, "NX_TP_HIGH")) { *value = 0; result = true; }
        else if (!_stricmp(name, "NX_TP_ABOVE_NORMAL")) { *value = 1; result = true; }
        else if (!_stricmp(name, "NX_TP_NORMAL")) { *value = 2; result = true; }
        else if (!_stricmp(name, "NX_TP_BELOW_NORMAL")) { *value = 3; result = true; }
        else if (!_stricmp(name, "NX_TP_LOW")) { *value = 4; result = true; }
    }
    return result;
}

