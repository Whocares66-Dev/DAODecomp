#include "CameraControllerExplore.h"
#include "CCObject.h"
#include "Math/Vector3.h"
#include "ECBase/ECDynArray.h"
#include <math.h>
#include <xmmintrin.h>

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;


inline Vector3* Vector3::Normalized(Vector3* __restrict out, const Vector3* v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f) {
        Vector3* u = Vector3::UnitX();
        out->x = u->x; out->y = u->y; out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r; out->y = v->y * r; out->z = v->z * r;
    return out;
}

// FUNCTION: 0x00770230
bool CameraControllerExplore::PartyInView(CCObject* obj, std::vector<unsigned int>* party, Math::Vector4f* offset)
{
    static float s_inViewMargin = 0.5f;
    CameraControllerExplore* self = this;
    CCObject* first = obj;
    std::vector<unsigned int>* list = party;
    struct __declspec(align(16)) AlignedVec4 { float x, y, z, w; };
    AlignedVec4 dir;
    AlignedVec4 diff;
    AlignedVec4 p;
    AlignedVec4 t;
    diff.x = 0.0f;
    diff.y = 0.0f;
    (volatile float&)diff.z = 0.0f;

    if (offset != 0) {
        __m128 s = _mm_add_ps(*(__m128*)&obj->position, *(__m128*)offset);
        _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&self->focus.x), s));
        diff.z = 0.0f;
    }
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    float z = 0.0f;
    float lengthSquared = diff.x * diff.x + diff.y * diff.y + z * z;
    float len = sqrtf(lengthSquared);
    if (len > 0.000001f) {
        *(__m128*)&dir = *(__m128*)Vector3::Normalized((Vector3*)&p, (Vector3*)&diff);
    }
    float m = obj->PersonalSpace() + s_inViewMargin;
    t.x = dir.x * m;
    const double scale = m;
    t.y = dir.y * scale;
    t.z = dir.z * scale;
    *(__m128*)&p = _mm_add_ps(*(__m128*)&t, *(__m128*)&diff);
    if (self->ObjectScreenPosition(obj, (const Math::Vector4f*)&p)) {
        return true;
    }
    for (unsigned int i = 0; i < list->size(); ++i) {
        unsigned int* e = &(*reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(list))[i];
        CCObject* o = *(CCObject**)*e;
        if (o != first) {
            float m2 = o->PersonalSpace() + s_inViewMargin;
            t.x = dir.x * m2;
            const double scale = m2;
            t.y = dir.y * scale;
            t.z = dir.z * scale;
            *(__m128*)&p = _mm_add_ps(*(__m128*)&t, *(__m128*)&diff);
            if (self->ObjectScreenPosition(o, (const Math::Vector4f*)&p)) {
                return true;
            }
        }
    }
    return false;
}
