#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include "Math/Vector3.h"

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};
struct Mat4
{
    Vec4 r0, r1, r2, r3;
};

namespace Umbra
{
class Frustum
{
  public:
    Frustum();
    float left, right, top, bottom, nearPlane, farPlane;
    int ortho;
};
class Camera
{
  public:
    void setCameraToCellMatrix(Mat4 *m);
    void setFrustum(Frustum *f);
};
} // namespace Umbra

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl ResolveCasterVisibility(void *partition);
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{

extern Math::Vector4f s_lightDirection;

class Partition
{
  public:
    unsigned char SetUpLightCamera(void *arg);

  private:
    int pad0[0xD0 / 4];
    Math::Vector4f sliceCorners[5];
    int pad1[(0x680 - 0x110 - 0x10) / 4];
    Umbra::Camera *umbraCamera;
    int pad2[(0x690 - 0x684) / 4];
    Math::Vector4f sliceCenter;
};

} // namespace ShadowMaps
} // namespace Renderer

// FUNCTION: 0x00452F90
unsigned char Renderer::ShadowMaps::Partition::SetUpLightCamera(void *arg)
{
    __declspec(align(16)) struct CameraLocals
    {
        Vec4 temp;
        int unused[3];
        float reach;
        Vec4 light;
        Vec4 up;
        union {
            Vec4 center;
            int frustumStorage[8];
        };
        Mat4 m;
        Vector3 nrm;
        int unusedNrm;
        Mat4 copy;
    } locals;
    Vec4 &temp = locals.temp;
    Vec4 &center = locals.center;
    Mat4 &m = locals.m;
    Mat4 &copy = locals.copy;
    Vector3 &nrm = locals.nrm;
    Vec4 &light = locals.light;
    light.x = Renderer::ShadowMaps::s_lightDirection.x;
    light.y = s_lightDirection.y;
    light.z = s_lightDirection.z;
    locals.up.y = 0.0f;
    locals.up.z = 1.0f;
    float ad = fabsf(light.x * 0.0f + light.y * 0.0f + light.z);
    if ((double)ad - 1.0 < (double)0.001f)
    {
        locals.up.y = 1.0f;
        locals.up.z = 0.0f;
    }
    Vector3 &dir = *(Vector3 *)&temp;
    dir.x = locals.up.z * light.y - light.z * locals.up.y;
    dir.y = light.z * 0.0f - light.x * locals.up.z;
    dir.z = locals.up.y * light.x - light.y * 0.0f;
    Vector3::Normalized(&nrm, &dir);

    *(__m128 *)&center = *(__m128 *)&sliceCenter;
    Vec4 &diff = temp;
    *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&sliceCorners[4], *(__m128 *)&center);
    float len = (float)sqrt((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z);
    locals.reach = len > 80.0f ? len : 80.0f;
    Vec4 &scale = temp;
    scale.x = locals.reach * Renderer::ShadowMaps::s_lightDirection.x;
    scale.y = locals.reach * s_lightDirection.y;
    scale.z = locals.reach * s_lightDirection.z;
    Vec4 &pos = temp;
    *(__m128 *)&pos = _mm_sub_ps(*(__m128 *)&center, *(__m128 *)&scale);

    m.r0.x = nrm.x;
    m.r0.y = nrm.y;
    m.r0.z = nrm.z;
    m.r0.w = 0.0f;
    m.r1.x = 0.0f;
    m.r1.y = locals.up.y;
    m.r1.z = locals.up.z;
    m.r1.w = 0.0f;
    m.r2.x = light.x;
    m.r2.y = light.y;
    m.r2.z = light.z;
    m.r2.w = 0.0f;
    m.r3.x = pos.x;
    m.r3.y = pos.y;
    m.r3.z = pos.z;
    m.r3.w = 1.0f;
    memcpy(&copy, &m, sizeof(m));
    umbraCamera->setCameraToCellMatrix(&copy);
    Umbra::Frustum &fr = *(Umbra::Frustum *)locals.frustumStorage;
    fr.Umbra::Frustum::Frustum();
    fr.left = -len;
    fr.right = len;
    fr.top = len;
    fr.bottom = -len;
    fr.nearPlane = 0.001f;
    fr.farPlane = locals.reach + locals.reach;
    fr.ortho = 1;
    umbraCamera->setFrustum(&fr);
    Renderer::ShadowMaps::ResolveCasterVisibility(this);
    return true;
}
