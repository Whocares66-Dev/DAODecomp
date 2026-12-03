// The original translation unit of the object 0x0053E380..0x0053EB80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define NEG(out, vv) (*(Vector3f *)(out) = -*(const Vector3f *)(vv))
#define CPY(out, vv) (*(Vector3f *)(out) = *(const Vector3f *)(vv))
#include "GraphicsStructures/SpawnVolumeSphere.h"
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "Quaternion.h"

extern unsigned g_randomState;

__forceinline float RandomUnitFloat()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (float)((float)(int)((g_randomState >> 16) & 0x7fff) * 3.0518509447574615e-05);
}

#include "GraphicsStructures/SpawnVolumeCylinder.h"
#include <new>

namespace
{
struct __declspec(align(16)) VectorStorage : Vector3
{
};

} // namespace

static __forceinline void Cross(Vector3 &result, float leftZ, float leftY, float leftX, const Vector3 &right)
{
    result.x = leftY * right.z - leftZ * right.y;
    result.y = leftZ * right.x - leftX * right.z;
    result.z = leftX * right.y - leftY * right.x;
}

#include "GraphicsStructures/SpawnVolumeBox.h"

static __forceinline int RandInt()
{
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    return (g_randomState >> 16) & 0x7fff;
}

static __forceinline unsigned NextRandom(unsigned state)
{
    state = state * 0x343fd + 0x269ec3;
    g_randomState = state;
    return (state >> 16) & 0x7fff;
}

// From src/Rendering/0x0053E380_GraphicsStructures_SpawnVolumeSphere_Sample.cpp
// FUNCTION: 0x0053E380
void GraphicsStructures::SpawnVolumeSphere::Sample(Vector3 *position, Vector3 *normal, bool within, bool invertNormals,
                                                   bool normalsAsDirection)
{
    float *outPosition = (float *)position;
    float *outNormal = (float *)normal;
    float r = this->radius;
    if (within)
        r *= RandomUnitFloat();
    float yaw = (float)(RandomUnitFloat() * 360.0);
    float pitch = (float)(RandomUnitFloat() * 180.0);
    Math::Vector4f rv, n;
    Vector3 *p = Vector3::Normalized(reinterpret_cast<Vector3 *>(&n),
                                     Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rv),
                                                              &Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f),
                                                              reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ())));
    ((Vector3f *)outNormal)->simd = *reinterpret_cast<const __m128 *>(p);
    Math::Vector4f pos;
    pos.x = r * outNormal[0];
    pos.y = outNormal[1] * r;
    pos.z = r * outNormal[2];
    ((Vector3f *)outPosition)->simd = pos.v;
    if (normalsAsDirection)
    {
        if (invertNormals)
        {
            Math::Vector4f neg;
            neg.x = -outNormal[0];
            neg.y = -outNormal[1];
            neg.z = -outNormal[2];
            ((Vector3f *)outNormal)->simd = neg.v;
        }
    }
    else
    {
        ((Vector3f *)outNormal)->simd = Vector3f::UnitZ().simd;
    }
}

GraphicsStructures::SpawnVolumeSphere *CreateSpawnVolumeSphere()
{
    return new GraphicsStructures::SpawnVolumeSphere;
}

// FUNCTION: 0x0053E540
void GraphicsStructures::SpawnVolumeCylinder::Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                                                     bool invertNormals, bool normalsAsDirection)
{
    unsigned state = g_randomState * 0x343fd + 0x269ec3;
    float radialDistance = this->radius;
    float signedFraction = (float)((double)(float)(int)(state >> 16 & 0x7fff) * 6.103701889514923e-05 - 1.0);
    float axialDistance = signedFraction * this->height * 0.5;
    if (within)
    {
        state = state * 0x343fd + 0x269ec3;
        float fraction = (float)((double)(int)(state >> 16 & 0x7fff) * 3.0518509447574615e-05);
        radialDistance *= fraction;
    }
    g_randomState = state * 0x343fd + 0x269ec3;
    float angleFraction = (float)(int)(g_randomState >> 16 & 0x7fff) * 3.0518509447574615e-05;
    float angle = (float)((angleFraction + angleFraction) * 3.1415927410125732);
    const Vector3f &unitZ = Vector3f::UnitZ();
    const Vector3 &cylinderAxis = *reinterpret_cast<const Vector3 *>(&this->axisX);
    VectorStorage cross;
    Cross(cross, unitZ.z, unitZ.y, unitZ.x, cylinderAxis);
    VectorStorage tangent;
    Vector3::Normalized(&tangent, &cross);
    Quaternion &rotation = *new (&cross) Quaternion;
    rotation.FromAxisAngle(&cylinderAxis.x, angle);

    VectorStorage rotatedTangent;
    Vector3 *direction = Quaternion::RotateVector(&rotatedTangent, &rotation, &tangent);

    VectorStorage unitDirection;
    *(__m128 *)outNormal = *(__m128 *)Vector3::Normalized(&unitDirection, direction);

    VectorStorage radial, axial;
    const Vector3 *normal = outNormal;
    radial.x = radialDistance * normal->x;
    const float normalY = normal->y;
    const float scale = radialDistance;
    radial.y = normalY * scale;
    radial.z = scale * normal->z;

    const float *axisData = &this->axisX;
    axial.x = axialDistance * axisData[0];
    axial.y = axialDistance * axisData[1];
    axial.z = axialDistance * axisData[2];
    *(__m128 *)outPosition = _mm_add_ps(*(__m128 *)&axial, *(__m128 *)&radial);

    if (normalsAsDirection)
    {
        if (invertNormals)
        {
            VectorStorage neg;
            neg.x = -outNormal->x;
            neg.y = -outNormal->y;
            neg.z = -outNormal->z;
            *(__m128 *)outNormal = *(__m128 *)&neg;
        }
    }
    else
    {
        *(__m128 *)outNormal = Vector3f::UnitZ().simd;
    }
}

// From src/Rendering/0x0053E790_GraphicsStructures_SpawnVolumeBox_Sample.cpp
// FUNCTION: 0x0053E790
void GraphicsStructures::SpawnVolumeBox::Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                                                bool invertNormals, bool normalsAsDirection)
{
    unsigned s1 = g_randomState * 0x343fd + 0x269ec3;
    float rx = (float)(int)(s1 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->x = (maxX - minX) * rx + minX;
    unsigned s2 = s1 * 0x343fd + 0x269ec3;
    float ry = (float)(int)(s2 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->y = (maxY - minY) * ry + minY;
    unsigned s3 = s2 * 0x343fd + 0x269ec3;
    float rz = (float)(int)(s3 >> 16 & 0x7fff) * 3.0518509447574615e-05f;
    outPosition->z = (maxZ - minZ) * rz + minZ;
    unsigned s4 = s3 * 0x343fd + 0x269ec3;
    unsigned r = s4 >> 16 & 0x7fff;
    if (within != 1)
    {
        switch (r % 6)
        {
        case 0:
            outPosition->x = minX;
            NEG(outNormal, ((Vector3 *)&Vector3f::UnitX()));
            break;
        case 1:
            outPosition->x = maxX;
            CPY(outNormal, ((Vector3 *)&Vector3f::UnitX()));
            break;
        case 2:
            outPosition->y = minY;
            NEG(outNormal, Vector3::UnitY());
            break;
        case 3:
            outPosition->y = maxY;
            CPY(outNormal, Vector3::UnitY());
            break;
        case 4:
            outPosition->z = minZ;
            NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        default:
            outPosition->z = maxZ;
            CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
            break;
        }
    }
    unsigned r2 = NextRandom(s4);
    if (normalsAsDirection)
    {
        if (within == 1)
        {
            switch (r2 % 3)
            {
            case 0:
                if (outPosition->x - minX < maxX - outPosition->x)
                    NEG(outNormal, ((Vector3 *)&Vector3f::UnitX()));
                else
                    CPY(outNormal, ((Vector3 *)&Vector3f::UnitX()));
                break;
            case 1:
                if (outPosition->y - minY < maxY - outPosition->y)
                    NEG(outNormal, Vector3::UnitY());
                else
                    CPY(outNormal, Vector3::UnitY());
                break;
            default:
                if (outPosition->z - minZ < maxZ - outPosition->z)
                    NEG(outNormal, (Vector3 *)&Vector3f::UnitZ());
                else
                    CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
                break;
            }
            if (invertNormals)
                NEG(outNormal, (Vector3 *)outNormal);
        }
    }
    else
    {
        CPY(outNormal, (Vector3 *)&Vector3f::UnitZ());
    }
}

GraphicsStructures::SpawnVolumeBox *CreateSpawnVolumeBox()
{
    return new GraphicsStructures::SpawnVolumeBox;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool GraphicsStructures::SpawnVolume::vf04()
{
    return false;
}
