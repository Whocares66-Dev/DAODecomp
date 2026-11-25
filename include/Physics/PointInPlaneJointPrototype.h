#pragma once
#include "Physics/JointPrototype.h"

namespace Physics {
// vftable 0x00AFE0BC: scalar deleting destructor 0x005AF300, GetMemoryFootprint (inherited, 0x005AF290), CreateJoint 0x008351A0,
// Clone 0x00836E80.
class PointInPlaneJointPrototype : public JointPrototype {
public:
    PointInPlaneJointPrototype();
    virtual ~PointInPlaneJointPrototype() {}
    virtual void* CreateJoint(ActorRef*, ActorRef*);
    virtual JointPrototype* Clone();
};
}
