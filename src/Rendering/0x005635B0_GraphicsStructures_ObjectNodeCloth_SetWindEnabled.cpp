#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsCloth.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsScene.h"
namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void SetWindEnabled(bool enabled);
private:
    int pad0[0x3d4 / 4];
    Physics::PhysicsCloth* physicsCloth;
    int pad1[(0x490 - 0x3d8) / 4];
    bool windEnabled;
};

}

// FUNCTION: 0x005635B0
void GraphicsStructures::ObjectNodeCloth::SetWindEnabled(bool enabled)
{
    windEnabled = enabled;
    if (!enabled && physicsCloth != 0) {
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xc);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xd);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xe);
    }
}
