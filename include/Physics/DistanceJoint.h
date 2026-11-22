#pragma once
#include "Physics/Joint.h"


namespace Physics {

}

namespace Physics {
class DistanceJoint : public Physics::Joint {
public:
    virtual ~DistanceJoint() {}
    DistanceJoint* ScalarDelete(unsigned char flags);
};
}
