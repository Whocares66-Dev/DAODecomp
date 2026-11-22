#pragma once
#include "Physics/Joint.h"


namespace Physics {

}

namespace Physics {
class FixedJoint : public Physics::Joint {
public:
    virtual ~FixedJoint() {}
    FixedJoint* ScalarDelete(unsigned char flags);
};
}
