#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Physics/IPhysicsController.h"
#include <Multithreading/Mutex.h>
class NxBoxController;
class NxController;
class NxVec3;

namespace Physics
{
class PhysicsScene;
} // namespace Physics

namespace Physics
{
class IPhysicsControllerBox : public IPhysicsController
{
};
} // namespace Physics

namespace Physics
{
class PhysicsControllerBox : public Physics::IPhysicsControllerBox
{
  public:
    virtual ~PhysicsControllerBox(); // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(int *size,
                                    int *extra); // override slot 1, matched, 0x00837CC0
    virtual int GetType();                       // slot 2, 0x0079B310 (box type 1)
    virtual void QueueRelease();                 // new slot 3, matched, 0x00837CE0
    virtual void Move(float *p, unsigned int a2, float a3, unsigned char *a4, float a5,
                      unsigned int *a6);              // new slot 4, matched, 0x00838240
    virtual void SetCollision(unsigned char enabled); // new slot 5, matched, 0x00837D00
    virtual bool GetCollision(int a0);                // new slot 6, matched, 0x00837D20
    virtual bool SetPosition(const float *pos);       // new slot 7, matched, 0x00838310
    virtual float *GetDebugPosition(float *dst);      // new slot 8, matched, 0x00838380
    virtual void SetStepOffset(float offset);         // new slot 9, matched, 0x00837DD0
    virtual void SetCollisionEnabled(int enabled);    // new slot 10, matched, 0x00838410
    virtual void SetInteraction(int value);           // new slot 11, matched, 0x00838460
    virtual int GetInteraction();                     // new slot 12, matched, 0x008384B0
    virtual void ReportSceneChanged();                // new slot 13, matched, 0x00837E20
    virtual bool IsCollidingDown();                   // slot 14, 0x00838210
    virtual bool IsCollidingSides();                  // new slot 15, matched, 0x00838220
    virtual bool IsCollidingUp();                     // new slot 16, matched, 0x00838230
    virtual void SetUserObject(Graphics::IMemoryFootprint *userObject);     // new slot 17, matched, 0x00837FB0
    virtual Graphics::IMemoryFootprint *GetUserObject();                    // new slot 18, matched, 0x00838010
    virtual void SetTrigger(int trigger);             // new slot 19, matched, 0x008385F0
    virtual void SetActorUserData(void *userData);    // new slot 20, matched, 0x00838070
    virtual void SetActorGroup(int group);            // new slot 21, matched, 0x008380C0
    virtual void SetShapesGroup(int arg);             // new slot 22, matched, 0x00838650
    virtual void SetGroupsMask(unsigned int mask);    // new slot 23, matched, 0x00838120
    virtual ::NxBoxController *GetNxBoxController();  // slot 24, 0x007B51E0 (getter of +0x8)
    virtual NxVec3 GetExtents();                      // new slot 25, matched, 0x00838500
    virtual bool SetExtents(float *extents);          // new slot 26, matched, 0x00838580
    PhysicsControllerBox(PhysicsScene *scene,
                         ::NxController *controller); // 0x008381A0
    PhysicsScene *scene;                              // +0x4
    union {
        ::NxBoxController *shape;
        ::NxController *controller;
    }; // +0x8, the PhysX box controller
    bool collidingDown;  // +0xC
    bool collidingSides; // +0xD
    bool collidingUp;    // +0xE
    union {
        unsigned char collisionEnabled;
        bool isCollisionEnabled;
    }; // +0xF
    char pad_0010[4]; // the constructor (0x008381A0) never writes it and no
                      // virtual reads it; the allocation 0x00821CFE pushes 0x14
};
} // namespace Physics

typedef char PhysicsControllerBox_size[sizeof(Physics::PhysicsControllerBox) == 0x14 ? 1 : -1];
