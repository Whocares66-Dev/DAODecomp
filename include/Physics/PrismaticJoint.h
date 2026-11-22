#pragma once
#include "Physics/Joint.h"


namespace Physics {

}

namespace Physics {
class PrismaticJoint : public Physics::Joint {
public:
    virtual ~PrismaticJoint() {}
    PrismaticJoint* ScalarDelete(unsigned char flags);
};
}
