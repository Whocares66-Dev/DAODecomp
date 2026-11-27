#include "MovementController.h"
#include "MovementPath.h"
#include <math.h>
#include <xmmintrin.h>

struct __declspec(align(16)) MovementUpdate {
    Math::Vector4f position;    // +0x00
    Math::Vector4f direction;   // +0x10
    Math::Vector4f ground;      // +0x20
    int milliseconds;           // +0x30
    int area;                   // +0x34
    void* target;               // +0x38
};

static __forceinline float Distance2DInline(const Math::Vector4f& a, const Math::Vector4f& b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float zero = 0.0f;
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + zero * zero;
    return sqrtf(s);
}

// FUNCTION: 0x00A63E80
float MovementController::DistanceToEnd(MovementUpdate* frame)
{
    float result = 0.0f;
    MovementPath* p = path;
    ECBase::ECDynArray< ::Vector3>* w = &p->path->waypoints;
    ::Vector3* first = w->RawFirst();
    MovementUpdate* f = (MovementUpdate* volatile&)frame;
    if ((first == 0 ? 0 : (int)(w->RawLast() - first)) > 0) {
        Math::Vector4f wp;
        p->GetWaypoint(&wp, (int)p->path->waypoints.size() - 1);
        result = Distance2DInline(f->position, wp);
    }
    return result;
}
