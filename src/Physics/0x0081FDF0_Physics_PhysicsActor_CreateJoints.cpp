#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#include "Physics/JointPrototype.h"

template<> void std::vector<Physics::Joint*>::push_back(Physics::Joint* const& value);  // out of line, 0x0049D170

namespace Physics {
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void Lock(int flag);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
}

// FUNCTION: 0x0081FDF0
void Physics::PhysicsActor::CreateJoints()
{
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);

    unsigned int count = jointPrototypes.size();
    for (unsigned int i = 0; i < count; i++) {
        void* other = object->FindActorBySimulatableNodeName(&jointPrototypes[i]->name);
        Joint* joint = (Joint*)jointPrototypes[i]->CreateJoint((ActorRef*)this, (ActorRef*)other);
        if (joint != 0)
            joints.push_back(joint);
    }
    jointPrototypes.Clear(false);
    PhysicsManager::Get()->Unlock();
    owner->mutex.Unlock();
}