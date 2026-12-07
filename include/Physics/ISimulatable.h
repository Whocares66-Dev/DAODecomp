#pragma once
namespace Graphics { class IBaseObject; }
namespace Physics { class IPhysicsScene; }
namespace ECBase { template <class T> class ECDynArray; }

#ifndef DAO_GRAPHICS_HAS_NESTED_IANIMATABLE
namespace Graphics
{
class IAnimatable;
}
#endif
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
    virtual __forceinline ~ISimulatable()
    {
    }
    virtual Graphics::IAnimatable *GetAnimatable() = 0;
    virtual void SetSimulatableUserData(void *value) = 0;
    virtual void *GetSimulatableUserData() = 0;
    virtual bool AttachToPhysicsScene(Physics::IPhysicsScene *scene) = 0;
    virtual bool DetachFromPhysicsScene(void *scene) = 0;
    virtual ISimulatableNode *FindSimulatableNodeByName(const ECBase::ECString *name) = 0;
    virtual void vf1C(unsigned int value) = 0;
    virtual Graphics::IBaseObject * vf20() = 0;
    virtual void AddGroupsMaskBits(unsigned int bits) = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void SetGroupsMask(unsigned int mask) = 0;
    virtual unsigned int GetPhysicsDescriptionNames(ECBase::ECDynArray<ECBase::ECString> *outNames) = 0;
    ISimulatable *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
