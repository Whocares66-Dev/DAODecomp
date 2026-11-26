#pragma once
#include "Physics/JointPrototype.h"

namespace Physics {
class PrismaticJointPrototype : public JointPrototype {
public:
    PrismaticJointPrototype();
    PrismaticJointPrototype(const ECBase::ECString& name);
    virtual ~PrismaticJointPrototype();
    virtual void* CreateJoint(ActorRef*, ActorRef*);
    virtual JointPrototype* Clone();
};
}
