#pragma once
#include "Math/Vector4f.h"
#include "Physics/IPhysicsController.h"
#include <Multithreading/Mutex.h>
class NxCapsuleController;
namespace Physics
{
class PhysicsScene;

class IPhysicsControllerCapsule : public IPhysicsController
{
};
class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule
{
  public:
    virtual ~PhysicsControllerCapsule(); // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(int *size,
                                    int *extra); // override slot 1, matched, 0x00837CC0
    virtual int GetType();                       // slot 2, folded with Stub::ReturnZero (0x004137B0)
    virtual void QueueRelease();                 // slot 3, matched, 0x00837CE0
    virtual void Move(const Math::Vector4f &displacement, unsigned int activeGroups, float minDistance,
                      unsigned int &collisionFlags, float sharpness,
                      const unsigned int *groupsMask);             // slot 4, matched, 0x00838240
    virtual void SetCollision(bool enabled);                       // slot 5, matched, 0x00837D00
    virtual bool GetCollision(int a0);                             // slot 6, matched, 0x00837D20
    virtual bool SetPosition(const float *pos);                    // slot 7, matched, 0x00838310
    virtual Math::Vector4f *GetDebugPosition(Math::Vector4f *dst); // slot 8, matched, 0x00838380
    virtual void SetStepOffset(float offset);                      // slot 9, matched, 0x00837DD0
    virtual void SetCollisionEnabled(bool enabled);                // slot 10, matched, 0x00838410
    virtual void SetInteraction(int value);                        // slot 11, matched, 0x00838460
    virtual int GetInteraction();                                  // slot 12, matched, 0x008384B0
    virtual void ReportSceneChanged();                             // slot 13, matched, 0x00837E20
    virtual bool IsCollidingDown();  // slot 14, folded with PhysicsControllerBox::IsCollidingDown (0x00838210)
    virtual bool IsCollidingSides(); // slot 15, matched, 0x00838220
    virtual bool IsCollidingUp();    // slot 16, matched, 0x00838230
    virtual void SetUserObject(IControllerHitHandler *userObject); // slot 17, matched, 0x00837FB0
    virtual IControllerHitHandler *GetUserObject();                // slot 18, matched, 0x00838010
    virtual void SetTrigger(bool trigger);                         // slot 19, matched, 0x008385F0
    virtual void SetActorUserData(void *userData);                 // slot 20, matched, 0x00838070
    virtual void SetActorGroup(int group);                         // slot 21, matched, 0x008380C0
    virtual void SetShapesGroup(int arg);                          // slot 22, matched, 0x00838650
    virtual void SetGroupsMask(unsigned int mask);                 // slot 23, matched, 0x00838120
    virtual ::NxController *GetNxController();                     // slot 24, 0x007B51E0
    virtual float GetRadius();                                     // slot 25, matched, 0x00837E50
    virtual bool SetRadius(float r);                               // slot 26, matched, 0x00837EA0
    virtual float GetHeight();                                     // slot 27, matched, 0x00837F00
    virtual bool SetHeight(float h);                               // slot 28, matched, 0x00837F50
    PhysicsControllerCapsule(PhysicsScene *s, NxCapsuleController *sh);
    PhysicsScene *scene;
    NxCapsuleController *shape;
    bool collidingDown;    // +0xC
    bool collidingSides;   // +0xD
    bool collidingUp;      // +0xE
    bool collisionEnabled; // +0xF
    char pad_0010[4];      // the constructor (0x00837D60) never writes it and no
                           // virtual reads it; the allocation (0x00821EA9 call) pushes
                           // 0x14
};
} // namespace Physics
