// Candidate for 0x00563550 GraphicsStructures::ObjectNodeCloth::SetRestMesh. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class MeshChunk;

class ObjectNodeCloth {
public:
    bool SetRestMesh(int unused, MeshChunk* prototype, bool tearable);
private:
    int pad0[0x3d8 / 4];
    MeshChunk* restMesh;
    bool tearable;
};

}

// FUNCTION: 0x00563550
bool GraphicsStructures::ObjectNodeCloth::SetRestMesh(int unused, MeshChunk* prototype, bool tearable)
{
    restMesh = prototype;
    this->tearable = tearable;
    return true;
}
