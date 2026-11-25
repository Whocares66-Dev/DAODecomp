#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x00548D50
void GraphicsStructures::Object::SetRoom(void* newRoom)
{
    void* r = newRoom;
    if (r != room) {
        GraphicsStructures::ObjectNode* node = rootNode;
        room = r;
        if (node != 0) {
            node->SetRoom(r);
        }
        GraphicsStructures::Dependency** volatile begin;
        GraphicsStructures::Dependency** volatile end;
        dependents.GetRange((GraphicsStructures::Dependency***)&begin, (GraphicsStructures::Dependency***)&end);
        GraphicsStructures::Dependency** p = begin;
        GraphicsStructures::Dependency** last = end;
        for (; p != last; ++p) {
            GraphicsStructures::Dependency* d = *p;
            if (d->IsObjectAttachment() == true) {
                static_cast<GraphicsStructures::ObjectAttachDependency*>(*p)->follower->SetRoom(r);
            }
        }
    }
}
