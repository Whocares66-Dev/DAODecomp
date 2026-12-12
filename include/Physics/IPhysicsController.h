#pragma once
#include "Graphics/IMemoryFootprint.h"

class NxController;
namespace Math
{
class Vector4f;
}

namespace Physics
{
struct ControllerShapeHit;
struct ControllersHit;

class IControllerHitHandler
{
  public:
    virtual ~IControllerHitHandler() // slot 0, deleted by CCCreature::DestroyPhysicsController
    {
    }
    virtual int onShapeHit(ControllerShapeHit *hit) = 0;  // slot 1, called by the report at 0x00837C39
    virtual int onControllerHit(ControllersHit *hit) = 0; // slot 2, called by the report at 0x00837C97
};

class IPhysicsController : public Graphics::IMemoryFootprint
{
  public:
    virtual int GetType() = 0;
    virtual void QueueRelease() = 0;
    virtual void Move(const Math::Vector4f &displacement, unsigned int activeGroups, float minDistance,
                      unsigned int &collisionFlags, float sharpness, const unsigned int *groupsMask) = 0;
    virtual void SetCollision(bool enabled) = 0;
    virtual bool GetCollision(int a0) = 0;
    virtual bool SetPosition(const float *pos) = 0;
    virtual Math::Vector4f *GetDebugPosition(Math::Vector4f *dst) = 0;
    virtual void SetStepOffset(float offset) = 0;
    virtual void SetCollisionEnabled(bool enabled) = 0;
    virtual void SetInteraction(int value) = 0;
    virtual int GetInteraction() = 0;
    virtual void ReportSceneChanged() = 0;
    virtual bool IsCollidingDown() = 0;
    virtual bool IsCollidingSides() = 0;
    virtual bool IsCollidingUp() = 0;
    virtual void SetUserObject(IControllerHitHandler *userObject) = 0;
    virtual IControllerHitHandler *GetUserObject() = 0;
    virtual void SetTrigger(bool trigger) = 0;
    virtual void SetActorUserData(void *userData) = 0;
    virtual void SetActorGroup(int group) = 0;
    virtual void SetShapesGroup(int arg) = 0;
    virtual void SetGroupsMask(unsigned int mask) = 0;
    virtual ::NxController *GetNxController() = 0; // slot 24, used by ProcessQueuedControllerReleases
};
} // namespace Physics
