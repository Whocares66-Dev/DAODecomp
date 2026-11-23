#pragma once
#include "dao_vc8_intrin.h"

// Retain the spline caller's unaligned four-float temporary type.
#define Vec4 ActionVec4
#include "EC/Cutscene/Actor/Action.h"
#undef Vec4

struct Vec4 { float x, y, z, w; };

namespace EC { namespace Cutscene {
struct SplineRotation {
    static __forceinline Vec4* RotateVector(Vec4* out, void* q, Vec4* v) {
        return static_cast<Vec4*>(::Quaternion::RotateVector(out, q, v));
    }
};
class Actor::ActionMoveSpline : public Actor::Action {
public:
    typedef SplineRotation Quaternion;
    ActionMoveSpline(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};
} }

#define SetStagePlace(position, flag) SetStagePlace(reinterpret_cast<const ActionVec4*>(position), flag)
