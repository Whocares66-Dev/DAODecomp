// Candidate for 0x0054F880 GraphicsStructures::Object::HasRemoteMaterial. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    bool HasRemoteMaterial();
    int pad0[0x2ec / 4];
    void* remoteMaterial;
};
}

// FUNCTION: 0x0054F880
bool GraphicsStructures::Object::HasRemoteMaterial()
{
    return remoteMaterial != 0;
}
