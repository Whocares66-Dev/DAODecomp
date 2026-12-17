#pragma once
namespace Physics
{
class IPhysicsScene;
}
namespace ECBase
{
template <class T> class ECDynArray;
}

namespace Graphics
{
class IAnimatable;
}

namespace ECBase
{
class ECString;
}

namespace Physics
{
class ISimulatableNode;

class ISimulatable
{
  public:
    virtual ~ISimulatable()
    {
    }
    virtual Graphics::IAnimatable *GetAnimatable() = 0;
    virtual void SetSimulatableUserData(void *value) = 0;
    virtual void *GetSimulatableUserData() = 0;
    virtual bool AttachToPhysicsScene(Physics::IPhysicsScene *scene) = 0;
    virtual bool DetachFromPhysicsScene(Physics::IPhysicsScene *scene) = 0;
    virtual ISimulatableNode *FindSimulatableNodeByName(const ECBase::ECString *name) = 0;
    virtual void SetActorObjectId(unsigned int value) = 0;
    virtual unsigned int GetActorObjectId() = 0;
    virtual void AddGroupsMaskBits(unsigned int bits) = 0;
    virtual unsigned int GetGroupsMask() = 0;
    virtual void SetGroupsMask(unsigned int mask) = 0;
    virtual unsigned int GetPhysicsDescriptionNames(ECBase::ECDynArray<ECBase::ECString> *outNames) = 0;
};
} // namespace Physics
