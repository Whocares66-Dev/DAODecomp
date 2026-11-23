#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(<NxMat34.h>, <C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h>)
#include <NxPhysics.h>
// Supply the missing PhysicsScene method from its definition at 0x0082C860.
// Keep the header's padding and class layout unchanged.
#define pad0 pad0[0x24]; void SetClothParameter(NxCloth*, float, int); typedef char ScenePadding
#include "Physics/PhysicsCloth.h"  // verified class header (tools/adopt.py)
#undef pad0
namespace Physics {
class PhysicsObject { public: virtual ~PhysicsObject(); PhysicsScene* scene; };
}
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
