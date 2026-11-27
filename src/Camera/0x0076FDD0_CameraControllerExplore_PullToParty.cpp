#include "CameraControllerExplore.h"
#include "CCObject.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>

template<> inline __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}

static __forceinline void ScaleVector(Math::Vector4f& result, const Math::Vector4f& v, float scale)
{
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
}

// FUNCTION: 0x0076FDD0
void CameraControllerExplore::PullToParty(float dt, bool inView, ECBase::ECDynArray<unsigned int>* party)
{
    static float s_pullRate = 30.0f;
    float offsetSquared = (panOffset.x * panOffset.x + panOffset.y * panOffset.y)
                        + panOffset.z * panOffset.z;
    if (offsetSquared < 1e-6f) {
        pullSpeed = 0.0f;
        return;
    }

    if (party->InlineSize() == 0)
        return;

    float bestDistanceSquared = 65505.0f;
    unsigned int nearest = 0;
    for (unsigned int i = 0; i < party->size(); ++i) {
        CCObject* member = *reinterpret_cast<CCObject**>((*party)[i]);
        Math::Vector4f delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&member->position.x), _mm_load_ps(&focus.x)));
        float z = 0.0f;
        double zSquared = (double)z * z;
        float distanceSquared = (float)((delta.x * delta.x + delta.y * delta.y) + zSquared);
        if (distanceSquared < bestDistanceSquared) {
            bestDistanceSquared = distanceSquared;
            nearest = i;
        }
    }

    CCObject* member = *reinterpret_cast<CCObject**>((*party)[nearest]);
    const Math::Vector4f* target = &member->position;
    float zero = 0.0f;
    if (inView) {
        float reducedSpeed = pullSpeed - s_pullRate * s_pullRate * dt;
        pullSpeed = reducedSpeed;
        pullSpeed = reducedSpeed > zero ? reducedSpeed : zero;
    } else {
        pullSpeed = s_pullRate * dt + pullSpeed;
    }

    if (pullSpeed > zero) {
        Math::Vector4f delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&target->x), _mm_load_ps(&focus.x)));
        Math::Vector4f direction;
        Vector3::Normalized(reinterpret_cast<Vector3*>(&direction), reinterpret_cast<const Vector3*>(&delta));
        ScaleVector(delta, direction, pullSpeed);
        ScaleVector(direction, delta, dt);
        *reinterpret_cast<__m128*>(&panOffset) =
            _mm_add_ps(*reinterpret_cast<__m128*>(&panOffset), *reinterpret_cast<__m128*>(&direction));
    }
}
