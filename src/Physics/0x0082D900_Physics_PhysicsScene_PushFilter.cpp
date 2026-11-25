#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Multithreading/ScopedLock.h"
#include "Graphics/IMemoryFootprint.h"
// out of line in the exe
template<> void std::vector<bool>::push_back(bool value);
template<> void std::vector<NxGroupsMask>::push_back(const NxGroupsMask& value);

namespace Physics {
// No PhysicsManager header yet (vftable 0x00B26A4C: slots 2/3 Lock 0x00818680 / Unlock 0x008186B0); the prefix this
// file calls
class PhysicsManager : public Graphics::IMemoryFootprint {
public:
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
}

// FUNCTION: 0x0082D900
void Physics::PhysicsScene::PushFilter(bool value, const NxGroupsMask& a, const NxGroupsMask& b)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    filterValues.push_back(value);
    filterMasks0.push_back(a);
    filterMasks1.push_back(b);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    if (nxScene->getFilterBool() != value) {
        nxScene->setFilterBool(value);
    }
    bool diffA = !GroupsMaskEquals(nxScene->getFilterConstant0(), a);
    if (diffA) {
        nxScene->setFilterConstant0(a);
    }
    bool diffB = !GroupsMaskEquals(nxScene->getFilterConstant1(), b);
    if (diffB) {
        nxScene->setFilterConstant1(b);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}
