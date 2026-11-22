#include "Physics/IPhysicsScene.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Mutex.h"

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual bool vf44();
};
class Contact {
public:
    PhysicsObject* first;
    PhysicsObject* second;
    int pad[6];
    static Contact s_empty;
};
class PhysicsManager {
public:
    virtual void Slot0(); virtual void Slot1(); virtual bool Lock(bool); virtual void Unlock();
    static PhysicsManager* Get();
};
class Physics { public: void ReserveContactVector(unsigned); };
}
namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T&);
    unsigned size() const { return first == 0 ? 0 : last-first; }
    T& operator[](unsigned i) { return i < (first ? last-first : 0) ? first[i] : Physics::Contact::s_empty; }
    int unk0; T* first; T* last; int unk0C;
};
}
namespace Physics {
class PhysicsScene : public IPhysicsScene {
public:
    virtual void GetFilteredContacts(void* out);
    Multithreading::Mutex mutex;
    char pad1[0xb4 - 0x24];
    std::vector<Contact> contacts;
};
}
// FUNCTION: 0x00826E60
void Physics::PhysicsScene::GetFilteredContacts(void* out)
{
    Multithreading::Mutex* m = &mutex;
    Multithreading::ScopedLock lock(m, false);
    lock.Lock(-1);
    m->Lock(-1);
    PhysicsManager::Get()->Lock(true);
    std::vector<Contact> v(contacts);
    ((Physics*)out)->ReserveContactVector(v.size());
    for (int i = v.size() - 1; i >= 0; --i) {
        if ((v[i].first && v[i].first->vf44()) ||
            (v[i].second && v[i].second->vf44())) {
            ((std::vector<Contact>*)out)->push_back(v[i]);
        }
    }
    PhysicsManager::Get()->Unlock();
    m->Unlock();
}
