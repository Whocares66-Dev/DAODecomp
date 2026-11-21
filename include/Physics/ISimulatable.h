#pragma once

namespace Physics {
class ISimulatable {
public:
    virtual __forceinline ~ISimulatable();
    virtual void GetAnimatable() = 0;
    virtual void SetSimulatableUserData() = 0;
    virtual void GetSimulatableUserData() = 0;
    virtual void AttachToPhysicsScene() = 0;
    virtual void DetachFromPhysicsScene() = 0;
    virtual void FindSimulatableNodeByName() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void AddGroupsMaskBits() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void SetGroupsMask() = 0;
    virtual void GetPhysicsDescriptionNames() = 0;
    ISimulatable* DeletingDestructor(unsigned char flags);
};
}


