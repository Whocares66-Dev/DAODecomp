#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x00547780
bool GraphicsStructures::Object::DetachFromPhysicsScene(void *physicsScene)
{
    unsigned i = 0;
    if (physicsObject != 0)
    {
        delete physicsObject;
    }
    physicsObject = 0;
    while (attachedObjects.InlineSize() != 0)
    {
        Object *e = attachedObjects[0];
        UnbindEmittersFromPhysics(static_cast<Graphics::IBaseObject *>(e));
    }
    for (; i < emitters.InlineSize(); ++i)
    {
        ObjectNodeEmitter *em = emitters[i];
        if (em->emitterBlueprint->flags130 & 1)
        {
            em->UnregisterPhysics(physicsScene);
        }
    }
    return true;
}
