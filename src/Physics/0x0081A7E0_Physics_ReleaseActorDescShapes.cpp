#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxUserAllocatorDefault.h>
class Physics { public: char pad0[0x58]; NxArray<NxShapeDesc*, NxUserAllocatorDefault> shapes; void ReleaseActorDescShapes(); };
// FUNCTION: 0x0081A7E0
void Physics::ReleaseActorDescShapes() { shapes.NxArray<NxShapeDesc*, NxUserAllocatorDefault>::~NxArray(); }
