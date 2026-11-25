#pragma once
#include "Physics/JointPrototype.h"

namespace Physics {
// vftable 0x00AFE0D0: scalar deleting destructor 0x005AF350, GetMemoryFootprint (inherited, 0x005AF290), CreateJoint 0x00835580,
// Clone 0x00836F30.
class PointOnLineJointPrototype : public JointPrototype {
public:
    PointOnLineJointPrototype();
    virtual ~PointOnLineJointPrototype() {}
    virtual void* CreateJoint(ActorRef*, ActorRef*);
    virtual JointPrototype* Clone();
};
}
