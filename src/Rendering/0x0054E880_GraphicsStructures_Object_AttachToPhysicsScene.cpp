#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Dependency.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"

__declspec(align(16)) struct Vec4fAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0054E880
bool GraphicsStructures::Object::AttachToPhysicsScene(void* physicsScene)
{
    Physics::ISimulatable* node = this;
    float inv;
    if (place.w != 0.0f) {
        inv = 1.0f / place.w;
    } else {
        inv = 1.0f;
    }
    Vec4fAligned pos;
    pos.x = inv * place.x;
    pos.y = place.y * inv;
    pos.z = inv * place.z;

    Physics::PhysicsScene* scene = (Physics::PhysicsScene*)physicsScene;
    Physics::PhysicsObject* newObj = scene->CreatePhysicsObject(&pos.x, node);
    Physics::PhysicsObject* old = physicsObject;
    if (old != 0) {
        delete old;
    }
    physicsObject = newObj;
    newObj->SetUnk2C(1);
    CreateNodePhysicsActors();
    physicsObject->CreateJoints();
    physicsObject->CreateLinkedObjects();
    physicsObject->AttachCloths();
    if (groupsMaskPending) {
        physicsObject->SetGroupsMask(groupsMask);
        groupsMaskPending = false;
    } else {
        groupsMask = physicsObject->GetGroupsMask();
    }
    physicsObject->SetUnk2C(2);

    for (unsigned int i = 0; i < emitters.InlineSize(); ++i) {
        emitters[i]->RegisterPhysics(physicsScene);
    }

    for (unsigned int i = 0; i < dependents.InlineSize(); ++i) {
        Dependency* d = dependents[i];
        if (d->IsAttachment()) {
            if (d->IsObjectAttachment()) {
                Object* follower = static_cast<GraphicsStructures::ObjectAttachDependency*>(d)->follower;
                BindEmittersToPhysics(follower);
            }
        }
    }
    return true;
}
