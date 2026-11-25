#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00548DD0
void GraphicsStructures::Object::SetRoomId(int roomId)
{
    GraphicsStructures::Dependency** begin;
    GraphicsStructures::Dependency** end;
    dependents.GetRange(&begin, &end);
    for (; begin != end; ++begin) {
        if ((*begin)->IsObjectAttachment() == true) {
            static_cast<GraphicsStructures::ObjectAttachDependency*>(*begin)->follower->SetRoomId(roomId);
        }
    }
    if (physicsObject == 0)
        return;
    physicsObject->SetRoomId(roomId);
}
