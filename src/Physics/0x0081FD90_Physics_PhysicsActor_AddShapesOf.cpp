#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsActor.h"

template<> void std::vector<NxShape*>::push_back(NxShape* const& value);  // out of line, 0x0086CC10

// FUNCTION: 0x0081FD90
void Physics::PhysicsActor::AddShapesOf(NxActor* actor) {
    unsigned int count = actor->getNbShapes();
    NxShape* const* list = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i) {
        NxShape* shape = list[i];
        shapes.push_back(shape);
    }
}