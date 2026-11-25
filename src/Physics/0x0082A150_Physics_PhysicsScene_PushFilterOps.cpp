#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Multithreading/ScopedLock.h"
#include "Graphics/IMemoryFootprint.h"

namespace Physics {
// No PhysicsManager header yet (vftable 0x00B26A4C: slots 2/3 Lock 0x00818680 / Unlock 0x008186B0); the prefix this
// file calls
class PhysicsManager : public Graphics::IMemoryFootprint {
public:
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
NxFilterOp __cdecl ToNxEnum(int* op);  // 0x00837690
}
// FUNCTION: 0x0082A150
void Physics::PhysicsScene::PushFilterOps(int a, int b, int c)
{
    NxFilterOp o1, o2, o3;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    FilterOps ops;
    ops.op0 = a;
    ops.op1 = b;
    ops.op2 = c;
    filterOps.push_back(ops);
    NxFilterOp e1 = ToNxEnum(&a);
    NxFilterOp e2 = ToNxEnum(&b);
    NxFilterOp e3 = ToNxEnum(&c);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    nxScene->getFilterOps(o1, o2, o3);
    if (e1 != o1 || e2 != o2 || e3 != o3) {
        nxScene->setFilterOps(e1, e2, e3);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}