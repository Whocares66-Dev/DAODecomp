#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"

// FUNCTION: 0x00827A10
template<> Physics::PhysicsScene::PhysicsEntityReport<unsigned int>::PhysicsEntityReport(const std::vector<unsigned int>* ignoredIds)
    : entities(0)
{
    this->ignoredIds = ignoredIds;
}
