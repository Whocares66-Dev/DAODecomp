#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00568270
void GraphicsStructures::Object::ReleaseContents(void* object)
{
    Object* o = (Object*)object;
    if (o != 0) {
        Graphics::IBaseObject* b = o;  // the IBaseObject sub-object (+8)
        unsigned int flags = b->GetFlags();
        if ((flags & 2) == 0 || o->rootNode != 0) {
            o->blueprint = 0;
            o->ClearAnimationArrays();
            o->renderableNodes.Clear(false);
            o->lightNodes.Clear(false);
            o->renderableNodes.Clear(false);
            o->emitters.Clear(false);
            CrustHookMap* m = o->crustMap;
            if (m != 0) {
                m->Tidy();
                ::operator delete(m);
                o->crustMap = 0;
            }
            if (o->physicsObject != 0) {
                delete o->physicsObject;
            }
            o->physicsObject = 0;
            ObjectNode* node = o->rootNode;
            node->~ObjectNode();
            if (o->rootNode != 0) {
                delete o->rootNode;
            }
            o->rootNode = 0;
            b->SetFlagBits(2);
        }
    }
}
