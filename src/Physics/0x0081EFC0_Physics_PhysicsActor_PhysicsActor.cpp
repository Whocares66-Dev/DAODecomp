#include "Physics/PhysicsActor.h"

// FUNCTION: 0x0081EFC0
Physics::PhysicsActor::PhysicsActor(int a, int b)
    : object((PhysicsObject*)a), scene((PhysicsScene*)b), nxActors(0), node(0), unk20(false), name(), unk40(-1),
      unk44(-1), shapes(0), triggerShapes(0), convexMeshes(0), triangleMeshes(0), jointPrototypes(0),
      linkedObjectPrototypes(0), joints(0), linkedObjects(0) {
}