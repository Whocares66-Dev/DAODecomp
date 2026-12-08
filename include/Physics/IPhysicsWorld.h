#pragma once
namespace ECBase { class ECString; }
namespace Physics { class PhysicsObject; class ISimulatable; }

namespace Physics
{
class PhysicsScene;
class IPhysicsScene;

class IPhysicsWorld
{
  public:
    virtual __forceinline ~IPhysicsWorld()
    {
    }
    virtual void BeginUpdate() = 0;
    virtual void UpdateScene(IPhysicsScene *scene) = 0;
    virtual PhysicsScene *CreateScene(bool flag) = 0;
    virtual void vfunction5(IPhysicsScene *scene, ISimulatable *obj) = 0;
    virtual void vfunction6(IPhysicsScene *scene, ISimulatable *obj) = 0;
    virtual void ReleaseScene(IPhysicsScene *scene) = 0;
    virtual void UpdateDebugLines(IPhysicsScene *scene) = 0;
    virtual void AddImpulseToAllActors(unsigned int index, float *a, float *b) = 0;
    virtual void AddRadialImpulse(unsigned int index, const float *position, float magnitude, float radius) = 0;
    IPhysicsWorld *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
