namespace NXU { char* EnumToString(int value); }
// FUNCTION: 0x0089D350 NXU::EnumToString
char* NXU::EnumToString(int value) {
    char* result = 0;
    switch (value) {
    case 0: return "NX_PRUNING_NONE";
    case 1: return "NX_PRUNING_OCTREE";
    case 2: return "NX_PRUNING_QUADTREE";
    case 3: return "NX_PRUNING_DYNAMIC_AABB_TREE";
    case 4: result = "NX_PRUNING_STATIC_AABB_TREE"; break;
    }
    return result;
}
