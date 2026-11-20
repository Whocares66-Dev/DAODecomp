#include <string.h>
namespace NXU { bool StringToEnum(char* name, int* value); }
// FUNCTION: 0x0089D3A0
bool NXU::StringToEnum(char* name, int* value) {
    bool result = false;
    if (name) {
        if (!_stricmp(name, "NX_PRUNING_NONE")) { *value = 0; result = true; }
        else if (!_stricmp(name, "NX_PRUNING_OCTREE")) { *value = 1; result = true; }
        else if (!_stricmp(name, "NX_PRUNING_QUADTREE")) { *value = 2; result = true; }
        else if (!_stricmp(name, "NX_PRUNING_DYNAMIC_AABB_TREE")) { *value = 3; result = true; }
        else if (!_stricmp(name, "NX_PRUNING_STATIC_AABB_TREE")) { *value = 4; result = true; }
    }
    return result;
}

