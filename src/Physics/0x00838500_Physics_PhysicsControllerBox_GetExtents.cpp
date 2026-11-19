// Candidate for 0x00838500 Physics::PhysicsControllerBox::GetExtents.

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
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int a);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class ShapeBase {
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
    virtual float* vf38();
};

class ControllerData {
public:
    int unk0;
    Multithreading::Mutex mutex;
};

class IPhysicsControllerBox {
public:
    virtual ~IPhysicsControllerBox();
};

class PhysicsControllerBox : public IPhysicsControllerBox {
public:
    ControllerData* data;
    ShapeBase* shape;
    virtual void vf08();
    virtual void QueueRelease();
    virtual void Move();
    virtual void SetCollision();
    virtual void GetCollision();
    virtual void SetPosition();
    virtual void GetDebugPosition();
    virtual void SetStepOffset();
    virtual void SetCollisionEnabled();
    virtual void SetInteraction();
    virtual void GetInteraction();
    virtual void ReportSceneChanged();
    virtual void vf38();
    virtual void IsCollidingSides();
    virtual void IsCollidingUp();
    virtual void SetUserObject(void* userObject);
    virtual void* GetUserObject();
    virtual void SetTrigger();
    virtual void SetActorUserData();
    virtual void SetActorGroup();
    virtual void SetShapesGroup();
    virtual void SetGroupsMask();
    virtual void vf60();
    virtual float* GetExtents(float* dst);
    virtual void SetExtents();
    virtual void GetMemoryFootprint(int* a, int* b);
};

float* ToNxVec3(float* dst, const float* src);

}

// FUNCTION: 0x00838500
float* Physics::PhysicsControllerBox::GetExtents(float* dst)
{
    float src[3];
    this->data->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    float* e = this->shape->vf38();
    src[0] = e[0];
    ControllerData* d = this->data;
    src[1] = e[1];
    src[2] = e[2];
    Physics::PhysicsManager::Get()->Unlock();
    d->mutex.Unlock();
    Physics::ToNxVec3(dst, src);
    return dst;
}
