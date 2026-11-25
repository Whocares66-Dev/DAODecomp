#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsActor.h"
#include "Physics/Joint.h"

// FUNCTION: 0x00820010
void Physics::PhysicsActor::GetJointsWithActor(PhysicsActor* actor, void* out)
{
    std::vector<Joint*>& found = *(std::vector<Joint*>*)out;
    for (unsigned i = 0; i < joints.size(); ++i) {
        void* a;
        void* b;
        joints[i]->GetActors(&a, &b);
        if (a == actor || b == actor) {
            Joint* joint = joints[i];
            found.push_back(joint);
        }
    }
}