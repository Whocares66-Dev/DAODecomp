// Candidate for 0x00563500 GraphicsStructures::ObjectNodeCloth::ClearPhysicsActor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void ClearPhysicsActor();
private:
    int pad0[0x3d0 / 4];
    int unk3D0;
};

}

// FUNCTION: 0x00563500
void GraphicsStructures::ObjectNodeCloth::ClearPhysicsActor()
{
    unk3D0 = 0;
}
