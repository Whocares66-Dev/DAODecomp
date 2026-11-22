#pragma once
#include "Physics/Joint.h"


namespace Physics {

}

namespace Physics {
class PointOnLineJoint : public Physics::Joint {
public:
    virtual ~PointOnLineJoint() {}
    PointOnLineJoint* ScalarDelete(unsigned char flags);
};
}
