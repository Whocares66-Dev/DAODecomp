// Candidate for 0x0055A360 GraphicsStructures::ObjectNodeMesh::GetMeshName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x174 / 4];
    char* field174;  // +0x174
    void* GetMeshName();
};
}

// FUNCTION: 0x0055A360
void* GraphicsStructures::ObjectNodeMesh::GetMeshName()
{
    return field174 + 0x130;
}
