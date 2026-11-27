#include <math.h>
#include <stdlib.h>
#include <xmmintrin.h>

#include "CProjectile.h"

using Math::Vector4f;

static __forceinline __m128 Difference(const Vector4f& a, const Vector4f& b)
{
    return _mm_sub_ps(a.v, b.v);
}

static __forceinline float Length(const Vector4f& vector, Vector4f& components)
{
    *(__m128*)&components = *(const __m128*)&vector;
    return (float)sqrt((float)(components.x * components.x + components.y * components.y +
                               components.z * components.z));
}

// FUNCTION: 0x007E76D0
void CProjectile::ScatterMissAim()
{
    struct {
        __declspec(align(16)) Vector4f value;
        Vector4f scatter;
    } scratch;
    struct {
        __declspec(align(16)) Vector3 backward;
        __declspec(align(16)) Vector3 missDirection;
        __declspec(align(16)) Vector4f delta;
        __declspec(align(16)) Vector3 radialDirection;
        __declspec(align(16)) Quaternion axisRotation;
        __declspec(align(16)) Vector3 perpendicular;
    } vectors;
    __declspec(align(16)) Vector4f targetPosition;
    Vector3& backward = vectors.backward;
    Vector3& missDirection = vectors.missDirection;
    Vector4f& delta = vectors.delta;
    Vector3& radialDirection = vectors.radialDirection;
    Quaternion& axisRotation = vectors.axisRotation;
    Vector3& perpendicular = vectors.perpendicular;
    float& scale = scratch.scatter.w;

    {
        __declspec(align(16)) Vector4f result;
        GetDestination(&result);
        *(__m128*)&targetPosition = *(__m128*)&result;
    }

    delta.v = Difference(targetPosition, position);
    {
        Vector3& normal = (Vector3&)scratch.value;
        Vector3::Normalized(&normal, (Vector3*)&delta);
        backward.x = -normal.x;
        backward.y = -normal.y;
        backward.z = -normal.z;
        const Vector3& up = *Vector3::UnitZ();
        normal.x = up.z * backward.y - up.y * backward.z;
        normal.y = up.x * backward.z - up.z * backward.x;
        normal.z = up.y * backward.x - up.x * backward.y;
        Vector3::Normalized(&perpendicular, &normal);
    }

    axisRotation.FromAxisAngle(&backward.x, (float)(-(rand() % 180)) * 0.017453279346227646);
    Quaternion::RotateVector(&radialDirection, &axisRotation, &perpendicular);

    delta.v = Difference(targetPosition, position);
    scale = (float)(1.0 < Length(delta, scratch.value) / 10.0 ?
                    1.0 : Length(delta, scratch.value) / 10.0);
    scale = (float)((double)rand() / 32767.0) * scale;
    static float s_minScatterScale = 0.2f;
    float scatterScale = scale < 0.20000000298023224 ? s_minScatterScale : scale;

    __m128 origin = *(__m128*)&position;
    Vector4f& offset = scratch.value;
    offset.x = scatterScale * radialDirection.x;
    offset.y = scatterScale * radialDirection.y;
    offset.z = scatterScale * radialDirection.z;
    *(__m128*)&delta = _mm_sub_ps(_mm_add_ps(*(__m128*)&offset, *(__m128*)&targetPosition), origin);
    Vector3::Normalized(&missDirection, (Vector3*)&delta);

    __declspec(align(16)) Vector4f reach;
    reach.x = (float)(missDirection.x * 1000.0);
    reach.y = (float)(missDirection.y * 1000.0);
    reach.z = (float)(missDirection.z * 1000.0);
    *(__m128*)&destination = _mm_add_ps(*(__m128*)&reach, *(__m128*)&position);

    Quaternion modelRotation = Quaternion::FromYawPitchRoll(
        Vector3::ToAngle(missDirection), Vector3::Elevation(&missDirection), 0.0f);
    SetModelRotation(&modelRotation);
    targetId = 0xffffffff;
}
