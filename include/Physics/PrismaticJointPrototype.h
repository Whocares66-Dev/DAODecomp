#pragma once
#include "Physics/JointPrototype.h"

namespace Physics {
class PrismaticJointPrototype : public JointPrototype {
public:
    PrismaticJointPrototype();
    PrismaticJointPrototype(const std::wstring& name);
    virtual ~PrismaticJointPrototype();
    virtual void* CreateJoint(ActorRef*, ActorRef*);
    virtual JointPrototype* Clone();
};
}
