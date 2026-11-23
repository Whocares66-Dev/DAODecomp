#include <string.h>
namespace NXU { bool StringToEnum(char* name, int* value); }
// FUNCTION: 0x0089D2D0
bool NXU::StringToEnum(char* name, int* value) {
    bool result = false;
    if (name) {
        if (_stricmp(name, "NX_SCT_RIGIDBODY") == 0) { *value = 0; result = true; }
        else if (_stricmp(name, "NX_SCT_FLUID") == 0) { *value = 1; result = true; }
        else if (_stricmp(name, "NX_SCT_CLOTH") == 0) { *value = 2; result = true; }
    }
    return result;
}
