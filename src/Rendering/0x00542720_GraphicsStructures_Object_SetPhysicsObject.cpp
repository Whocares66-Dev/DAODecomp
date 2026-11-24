#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00542720
void GraphicsStructures::Object::SetPhysicsObject(Physics::PhysicsObject* physicsObject)
{
    if (this->physicsObject != physicsObject) {
        if (this->physicsObject) {
            delete this->physicsObject;
        }
        this->physicsObject = physicsObject;
        physicsObject->SetOwner((char*)this + 0xC);
        if (rootNode) {
            rootNode->AttachPhysicsActors(this->physicsObject);
        }
    }
}
