#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Physics/IPhysicsScene.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/Mutex.h"
// The object header carries a thin scene dependency; retain this file's scene layout.
#define PhysicsScene PhysicsObjectScene
#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
#undef PhysicsScene

namespace Physics {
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
template<> class vector<Physics::Contact> {
    typedef Physics::Contact T;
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
// Preserve the caller's AL test despite the header's void return at slot 0x44.
static __forceinline bool ReadKinematicResult(Physics::PhysicsObject* object)
{
    typedef bool (__thiscall *Call)(Physics::PhysicsObject*);
    return reinterpret_cast<Call>((*reinterpret_cast<void***>(object))[0x44 / 4])(object);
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
        if ((v[i].first && ReadKinematicResult(v[i].first)) ||
            (v[i].second && ReadKinematicResult(v[i].second))) {
            ((std::vector<Contact>*)out)->push_back(v[i]);
        }
    }
    PhysicsManager::Get()->Unlock();
    m->Unlock();
}
