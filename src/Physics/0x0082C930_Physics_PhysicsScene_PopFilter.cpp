#include "Physics/IPhysicsScene.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#include <NxBox.h>
#include <string.h>
// The repository also provides an NxMat34 stand-in. Keep it outside the SDK namespace.
namespace dao_header_compat {
#include <NxMat34.h>
}
#include <NxPhysics.h>

#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>

namespace std {
template<class Container> class _Vb_const_iterator {
public:
    int data[3];
    bool operator*() const;
};

template<class T> class vector {
public:
    char pad0[4];
    T* first;
    T* last;
    int end;
    T& back();
    unsigned size() const { return first == 0 ? 0 : last - first; }
    void pop_back() { if (size() != 0) --last; }
};

template<> class vector<bool> {
public:
    unsigned count;
    char pad4[0x10];
    void pop_back();
    _Vb_const_iterator<vector<bool> > back();
};
}

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};



class PhysicsScene : public IPhysicsScene {
public:
    Multithreading::Mutex mutex;
    NxScene* nxScene;
    char pad1[0x144 - 0x28];
    std::vector<bool> boolStack;
    std::vector<NxGroupsMask> groups1;
    std::vector<NxGroupsMask> groups2;
    bool GroupsMaskEquals(const NxGroupsMask& a, const NxGroupsMask& b);
    void PopFilter();
};
}

namespace Physics {
// FUNCTION: 0x0082C930
void PhysicsScene::PopFilter()
{
    NxGroupsMask copy;
    Multithreading::Mutex* mp = &mutex;
    Multithreading::ScopedLock lock(mp, false);
    lock.Lock(-1);
    if (boolStack.count == 0)
        return;
    boolStack.pop_back();
    groups1.pop_back();
    groups2.pop_back();
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    nxScene->lockQueries();
    nxScene->setFilterBool(boolStack.back().operator*());
    nxScene->setFilterConstant0(groups1.back());
    nxScene->setFilterConstant1(groups2.back());
    const bool& want = boolStack.back().operator*();
    bool cur = nxScene->getFilterBool();
    if (cur != want) {
        nxScene->setFilterBool(want);
    }
    copy = groups1.back();
    if (!GroupsMaskEquals(copy, nxScene->getFilterConstant0())) {
        nxScene->setFilterConstant0(copy);
    }
    copy = groups2.back();
    if (!GroupsMaskEquals(copy, nxScene->getFilterConstant1())) {
        nxScene->setFilterConstant1(copy);
    }
    nxScene->unlockQueries();
    PhysicsManager::Get()->Unlock();
    mp->Unlock();
}
}
