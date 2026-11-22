// Candidate for 0x00563590 GraphicsStructures::ObjectNodeCloth::DisableSimulation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Physics/PhysicsCloth.h"  // verified class header (tools/adopt.py)
namespace Physics {



}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void DisableSimulation();
private:
    int pad0[0x3d4 / 4];
    Physics::PhysicsCloth* physicsCloth;   // +0x3D4
    int pad1[(0x444 - 0x3d8) / 4];
    bool unk444;
    bool unk445;
    bool unk446;
    bool simulationEnabled;                // +0x447
};

}

// FUNCTION: 0x00563590
void GraphicsStructures::ObjectNodeCloth::DisableSimulation()
{
    physicsCloth->SetStatic();
    simulationEnabled = false;
}
