// Candidate for 0x005380D0 EC::ModelPlacementArray::GetAt. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ModelPlacementArray {
public:
    void* GetAt(int index);
    char* base;
};
}

// FUNCTION: 0x005380D0
void* EC::ModelPlacementArray::GetAt(int index)
{
    return base + index * 0x140;
}
