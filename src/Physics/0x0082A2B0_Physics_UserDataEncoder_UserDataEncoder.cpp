#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/UserDataEncoder.h"

// out of line in the exe
template<> void std::vector<Physics::ActorUserRecord>::resize(size_type);  // 0x00827BD0, a jump to 0x00826B30
template<> void std::vector<Physics::ShapeUserRecord>::resize(size_type);  // 0x00827C40, a jump to 0x00826BC0

// FUNCTION: 0x0082A2B0
Physics::UserDataEncoder::UserDataEncoder(int count, PhysicsScene* scene)
    : actorRecords(0), shapeRecords(0), unk2C(0)
{
    actorRecordCount = 0;
    shapeRecordCount = 0;
    properties = 0;
    propertiesCapacity = 0;
    this->scene = scene;
    actorRecords.resize(count);
    shapeRecords.resize(count * 2);
    unk2C.ReserveIfAboveSize(count * 2);
}