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
    Math::Vector4f *p =
        Vector3::Normalized(&n, Quaternion::RotateVector(&rv, &Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f),
                                                         reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ())));
    ((Vector3f *)outNormal)->simd = p->v;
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
