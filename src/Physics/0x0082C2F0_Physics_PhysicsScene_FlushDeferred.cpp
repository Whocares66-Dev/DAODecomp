#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxClothVariableSet.h"
#include "Graphics/IMemoryFootprint.h"

namespace Physics {
// No PhysicsManager header yet (vftable 0x00B26A4C: slots 2/3 Lock 0x00818680 / Unlock 0x008186B0); the prefix this
// file calls
class PhysicsManager : public Graphics::IMemoryFootprint {
public:
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
}
// FUNCTION: 0x0082C2F0
void Physics::PhysicsScene::FlushDeferred()
{
    Multithreading::Mutex* m = &mutex;
    m->Lock(-1);
    PhysicsManager::Get()->Lock(true);
    ProcessQueuedObjectReleases();
    ProcessQueuedClothReleases();
    ProcessQueuedControllerReleases();
    for (IPhysicsVariableSet** cur = variableSets.Begin(); cur != variableSets.End(); ++cur) {
        (*cur)->Apply();
        ReleaseVariableSet(*cur);
    }
    PhysicsManager::Get()->Unlock();
    m->Unlock();
    variableSets.Clear(false);
}
