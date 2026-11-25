#include "CCObject.h"
#include "AnimBase.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>

// FUNCTION: 0x00695980
void CCObject::ApplyRootMotion(float dt)
{
    AnimBase* anim = GetAnimation();
    if (anim == 0) {
        return;
    }
    RootMotion* rm = &anim->rootMotion;
    Math::Vector4f pos;
    __m128 p = position.v;
    Math::Vector4f orient;
    orient.x = orientation.x;
    orient.y = orientation.y;
    pos.v = p;
    orient.z = orientation.z;
    if (!rm->Update(&pos, &orient, (int)(dt * 1000.0))) {
        return;
    }
    if (manualPlacement == 0) {
        MoveTo(dt, &pos, rm);
    } else {
        SetPosition(&pos, false);
    }
    orient.z = 0.0f;
    Math::Vector4f out;
    Math::Vector4f* r = (Math::Vector4f*)Vector3::Normalized((Vector3*)&out, (const Vector3*)&orient);
    orient.v = r->v;
    SetOrientation(&orient.v);
}