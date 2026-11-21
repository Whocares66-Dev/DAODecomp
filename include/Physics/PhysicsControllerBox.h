#pragma once

#include <Multithreading/Mutex.h>

namespace Physics {
class PhysicsScene {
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
    virtual int* GetRegistrySlot();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
}
namespace Physics {
class IPhysicsController : public Graphics::IMemoryFootprint {};
class IPhysicsControllerBox : public IPhysicsController {};
}

namespace Physics {
struct MutexHolder {
    int pad0;
    Multithreading::Mutex mutex;
};
}

namespace Physics {
class ControllerData;
class ShapeBase;
class NxController;
class PhysicsControllerBox : public Physics::IPhysicsControllerBox {
public:
    virtual ~PhysicsControllerBox();  // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);  // override slot 1, matched, 0x00837CC0
    virtual void vf08();  /* new slot 2, not yet matched */
    virtual void QueueRelease();  // new slot 3, matched, 0x00837CE0
    virtual void Move(float* p, unsigned int a2, float a3, unsigned char* a4, float a5, unsigned int* a6);  // new slot 4, matched, 0x00838240
    virtual void SetCollision(unsigned char enabled);  // new slot 5, matched, 0x00837D00
    virtual bool GetCollision(int a0);  // new slot 6, matched, 0x00837D20
    virtual bool SetPosition(const float* pos);  // new slot 7, matched, 0x00838310
    virtual float* GetDebugPosition(float* dst);  // new slot 8, matched, 0x00838380
    virtual void SetStepOffset(float offset);  // new slot 9, matched, 0x00837DD0
    virtual void SetCollisionEnabled(int enabled);  // new slot 10, matched, 0x00838410
    virtual void SetInteraction(int value);  // new slot 11, matched, 0x00838460
    virtual int GetInteraction();  // new slot 12, matched, 0x008384B0
    virtual void ReportSceneChanged();  // new slot 13, matched, 0x00837E20
    virtual void vf38();  /* new slot 14, not yet matched */
    virtual bool IsCollidingSides();  // new slot 15, matched, 0x00838220
    virtual bool IsCollidingUp();  // new slot 16, matched, 0x00838230
    virtual void SetUserObject(void* userObject);  // new slot 17, matched, 0x00837FB0
    virtual void* GetUserObject();  // new slot 18, matched, 0x00838010
    virtual void SetTrigger(int trigger);  // new slot 19, matched, 0x008385F0
    virtual void SetActorUserData(void* userData);  // new slot 20, matched, 0x00838070
    virtual void SetActorGroup(int group);  // new slot 21, matched, 0x008380C0
    virtual void SetShapesGroup(int arg);  // new slot 22, matched, 0x00838650
    virtual void SetGroupsMask(unsigned int mask);  // new slot 23, matched, 0x00838120
    virtual void vf60();  /* new slot 24, not yet matched */
    virtual float* GetExtents(float* dst);  // new slot 25, matched, 0x00838500
    virtual bool SetExtents(float* extents);  // new slot 26, matched, 0x00838580
    PhysicsControllerBox(int a, PhysicsScene* scene);
    union { int unk4; MutexHolder* holder; ControllerData* data; };
    union { PhysicsScene* unk8; ShapeBase* shape; NxController* controller; };
    bool unk0C;  // +0xC own, 1 files
    bool unk0D;  // +0xD own, 1 files
    bool unk0E;  // +0xE own, 1 files
    bool unk0F;  // +0xF own, 1 files
};
}
