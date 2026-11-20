#include <string.h>
namespace NXU { bool StringToEnum(char* name, int* value); }
// FUNCTION: 0x0089D600
bool NXU::StringToEnum(char* name, int* value) {
    bool result = false;
    if (name) {
        if (!_stricmp(name, "NX_X")) { *value = 0; result = true; }
        else if (!_stricmp(name, "NX_Y")) { *value = 1; result = true; }
        else if (!_stricmp(name, "NX_Z")) { *value = 2; result = true; }
    }
    return result;
}
