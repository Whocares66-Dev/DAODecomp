// Candidate for 0x00563570 GraphicsStructures::ObjectNodeCloth::EnableSimulation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Physics/PhysicsCloth.h"  // verified class header (tools/adopt.py)
namespace Physics {



}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void EnableSimulation();
private:
    int pad0[0x3d4 / 4];
    Physics::PhysicsCloth* physicsCloth;
    int pad1[0x6c / 4];
    char pad2;
    char pad3;
    char pad4;
    bool simulationEnabled;
};

}

// FUNCTION: 0x00563570
void GraphicsStructures::ObjectNodeCloth::EnableSimulation()
{
    physicsCloth->ClearStatic();
    simulationEnabled = true;
}
