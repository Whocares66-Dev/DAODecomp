#include <Multithreading/ScopedLock.h>
#include <Physics/IPhysicsScene.h>
namespace Physics {
class Contact {
public:
    void* ownerA;
    void* ownerB;
    float pointX, pointY, pointZ;
    float normalX, normalY, normalZ;
    static Contact s_empty;
};

class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& at(unsigned i) {
        if (i < size()) return (*this)[i];
        return T::s_empty;
    }
    vector(const vector& other);
    vector& operator=(const vector& other);
    void ReserveContactVector(unsigned int n);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Physics {
class PhysicsObject;
class PhysicsTrigger;
class PhysicsScene {
public:
    virtual ~PhysicsScene();
    virtual Physics::PhysicsObject* CreatePhysicsObject(int a, void* owner);
    virtual class PhysicsTrigger* CreateTrigger(int a, int b);
    virtual void CreateController();
    virtual void RaycastClosestSegment();
    virtual void RaycastClosestSegmentMasked();
    virtual void RaycastAllSegment();
    virtual void RaycastClosestRay();
    virtual void RaycastAllRay(int p1, float* origin, float* dir, unsigned p4, int p5);
    virtual void RaycastAnySegment();
    virtual bool RaycastAnyRay(float* origin, float* dir, unsigned int hitMask, bool flag);
    virtual void RaycastActor();
    virtual void OverlapSphere();
    virtual void OverlapCapsule();
    virtual void OverlapBox();
    virtual void SweepCapsule();
    virtual void SweepBox();
    virtual void CreateMaterial();
    virtual void ReleaseMaterial();
    virtual void ReleaseMaterialAndPrototype();
    virtual void ReleaseAllMaterials();
    virtual void EnableSimulation();
    virtual void DisableSimulation();
    virtual bool IsSimulationEnabled();
    virtual void Pause();
    virtual void Resume();
    virtual void SetTriggerReport(int value);
    virtual bool vfunction28();
    virtual void vfunction29(bool value);
    virtual void SetMuteActorPoseErrors(bool value);
    virtual void GetPromoteStaticToKinematic();
    virtual void SetPromoteStaticToKinematic(bool value);
    virtual void GetContacts(void* filter, std::vector<Contact>* out);
    virtual void GetFilteredContacts(void* out);
    virtual void LoadEnvStatPhys();
    virtual void SaveStaticPhysics();
    virtual void LoadStaticPhysics();
    virtual bool IsStaticPhysicsLoaded();
    virtual void Step();
    Multithreading::Mutex mutex;
    char pad1[0xb4 - 0x24];
    std::vector<Contact> contacts;
};
}

namespace Physics {
// FUNCTION: 0x00826CD0
void PhysicsScene::GetContacts(void* filter, std::vector<Contact>* out)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    std::vector<Contact> v(contacts);
    int n = v.first == 0 ? 0 : ((int)v.last - (int)v.first) >> 5;
    out->ReserveContactVector(n);
    if (filter == 0) {
        *out = v;
    } else {
        for (int i = v.size() - 1; i >= 0; --i) {
            if (v.at(i).ownerA == filter || v.at(i).ownerB == filter) {
                out->push_back(v.at(i));
            }
        }
    }
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}
}
