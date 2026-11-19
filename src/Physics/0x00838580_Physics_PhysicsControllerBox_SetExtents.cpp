namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Physics {

class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(bool wait);
    virtual void Unlock();
};

float* __cdecl ToNxVec3(float* dst, const float* src);

class NxController {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C(float* extents);
};

struct MutexHolder {
    int pad0;
    Multithreading::Mutex mutex;
};

class IPhysicsControllerBox {
public:
    virtual ~IPhysicsControllerBox();
};

class PhysicsControllerBox : public IPhysicsControllerBox {
public:
    bool SetExtents(float* extents);
    MutexHolder* holder;
    NxController* controller;
};

// FUNCTION: 0x00838580
bool PhysicsControllerBox::SetExtents(float* extents) {
    float v[3];
    holder->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    bool r = controller->vf3C(ToNxVec3(v, extents));
    MutexHolder* h = holder;
    PhysicsManager::Get()->Unlock();
    h->mutex.Unlock();
    return r;
}

}
