#include <vector>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}
namespace Physics {
class PhysicsManager {
public:
 virtual void Slot0(); virtual void Slot1(); virtual bool Lock(bool); virtual void Unlock();
 static PhysicsManager* Get();
};
class IPhysicsVariableSet {
public: virtual void vf00(); virtual void vf04();
};
}
namespace Core {
template<class T> class Vector : public std::vector<T> {
public:
 void VectorClear(bool);
 T* Begin() { if (!empty()) return &front(); return 0; }
 T* End() { if (!empty()) return &back() + 1; return 0; }
};
}
namespace Physics {
class PhysicsScene {
public:
 int unk0;
 Multithreading::Mutex mutex;
 int pad24[(0x104-0x24)/4];
 Core::Vector<IPhysicsVariableSet*> deferred;
 void ProcessQueuedObjectReleases();
 void ProcessQueuedClothReleases();
 void ProcessQueuedControllerReleases();
 void ReleaseVariableSet(IPhysicsVariableSet*);
 void FlushDeferred();
};
}
// FUNCTION: 0x0082C2F0
void Physics::PhysicsScene::FlushDeferred() {
 Multithreading::Mutex* m = &mutex;
 m->Lock(-1);
 PhysicsManager::Get()->Lock(true);
 ProcessQueuedObjectReleases();
 ProcessQueuedClothReleases();
 ProcessQueuedControllerReleases();
 for (IPhysicsVariableSet** cur = deferred.Begin(); cur != deferred.End(); ++cur) {
  (*cur)->vf04();
  ReleaseVariableSet(*cur);
 }
 PhysicsManager::Get()->Unlock();
 m->Unlock();
 deferred.VectorClear(false);
}

