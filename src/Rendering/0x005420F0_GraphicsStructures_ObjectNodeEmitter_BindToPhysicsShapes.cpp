#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "Physics/PhysicsActor.h"

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics {
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape* shape);
float __cdecl GetShapeVolume(NxShape* shape);
}

// FUNCTION: 0x005420F0
bool GraphicsStructures::ObjectNodeEmitter::BindToPhysicsShapes(void* actor, bool spawnOnSurface, bool useNormalForVelocity)
{
    Physics::PhysicsActor* physActor = static_cast<Physics::PhysicsActor*>(actor);
    bool bound = false;
    if (physActor != 0) {
        unsigned int count = physActor->shapes.size();
        for (unsigned int i = 0; i < count; ++i) {
            NxShape* shape = physActor->shapes[i];
            if (shape != 0 && Physics::GetShapeAllowEmitterSpawn(shape)) {
                unsigned int bindingIndex = shapes.size();
                shapes.ResizeZeroFilled(bindingIndex + 1);
                shapes[bindingIndex].actor = actor;
                shapes[bindingIndex].unk4 = 0.0f;
                shapes[bindingIndex].spawnOnSurface = spawnOnSurface;
                shapes[bindingIndex].useNormalForVelocity = useNormalForVelocity;
                f4d4 += Physics::GetShapeVolume(shape);
                bound = true;
                b4c0 = true;
            }
        }
    }
    return bound;
}
