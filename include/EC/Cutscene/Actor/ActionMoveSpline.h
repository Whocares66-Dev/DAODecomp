#pragma once
#include "dao_vc8_intrin.h"

// Retain the spline caller's unaligned four-float temporary type.
#define Vec4 ActionVec4
#define ValueAt(t) ValueAt(t); float SlopeAt(t)
#define ActionSpeakLine ActionSpeakLine; class ActionMoveSpline; \
    void SetStagePlace(const Vec4* localPosition, int flag)
#include "EC/Cutscene/Actor/Action.h"
#undef ActionSpeakLine
#undef ValueAt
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

#define travelSlope pad0[0x70 / 4]
#define originPos pad0[0xe0 / 4]
#define originOri pad0[0xf0 / 4]
#define SetStagePlace(position, flag) SetStagePlace(reinterpret_cast<const ActionVec4*>(position), flag)
#define Action(reader, actor) Action(static_cast<Gff4::StructReader*>(reader), \
                                    static_cast<EC::Cutscene::Actor*>(actor))
