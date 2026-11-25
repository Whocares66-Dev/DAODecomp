#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"

// FUNCTION: 0x008278E0
template<> bool Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::onEvent(unsigned int count, NxSweepQueryHit* hits)
{
    for (unsigned int i = 0; i < count; ++i) {
        bool found = false;
        if (ignoredIds) {
            unsigned int id = GetObjectId(hits[i]);
            for (std::vector<unsigned int>::const_iterator it = ignoredIds->begin(); it != ignoredIds->end(); ++it) {
                if (id == *it) found = true;
            }
        }
        if (!found) entities.push_back(hits[i]);
    }
    return true;
}