#include <windows.h>
#include <math.h>
#include "Renderer/ICameraInternal.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct __declspec(align(16)) Vector3
{
    float x, y, z;
    __forceinline Vector3()
    {
    }
    __forceinline Vector3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    static __forceinline float *UnitX();
    static void Normalized(Vector3 *__restrict out, const Vector3 *v);
    static __forceinline Vector3 Unit(const Vector3 &v)
    {
        Vector3 result;
        Normalized(&result, &v);
        return result;
    }
    static __forceinline float Dot(const Vector3 &a, const Vector3 &b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    static __forceinline Vector3 Cross(const Vector3 &a, const Vector3 &b)
    {
        return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }
};
__forceinline float *Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard |= 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}
void Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        float *u = UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
}
static __forceinline void SetSceneRow(Math::Matrix4x4f &matrix, unsigned row, float x, float y, float z, float w)
{
    Math::Vector4f values(x, y, z, w);
    matrix.SetRow(row, &values.x);
}

namespace Umbra
{
class Frustum
{
  public:
    Frustum();
    float left, right, top, bottom, nearPlane, farPlane;
    int orthographic;
};
class Camera
{
  public:
    void setCameraToCellMatrix(void *m);
    void setFrustum(Frustum *f);
    void setParameters(int a, int b);
};
} // namespace Umbra
namespace Renderer
{
class EclipseUmbraScene
{
  public:
    void UpdateUmbraCamera(ICameraInternal *camera);
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[8];
    Umbra::Camera *camera;
};
} // namespace Renderer
namespace Eclipse
{
class IGraphicsInternal
{
  public:
    virtual void unk00() = 0;
    virtual void unk04() = 0;
    virtual void unk08() = 0;
    virtual void unk0C() = 0;
    virtual void unk10() = 0;
    virtual void unk14() = 0;
    virtual void unk18() = 0;
    virtual void unk1C() = 0;
    virtual void unk20() = 0;
    virtual void unk24() = 0;
    virtual void unk28() = 0;
    virtual void unk2C() = 0;
    virtual void unk30() = 0;
    virtual void unk34() = 0;
    virtual void unk38() = 0;
    virtual int unk3C(int flags, float a, float b) = 0;
    virtual int unk40() = 0;
};
} // namespace Eclipse
extern Eclipse::IGraphicsInternal *g_graphics;
extern char g_rendererSceneEnabled;
extern const double DAT_00AE7D48;

// FUNCTION: 0x00466A20
void Renderer::EclipseUmbraScene::UpdateUmbraCamera(ICameraInternal *cam)
{
    Vector3 forward(0, 0, 0);
    cam->GetForward(&forward.x);
    Vector3 up(0, 0, 0);
    cam->GetUp(&up.x);
    Vector3 position(0, 0, 0);
    cam->GetPosition(&position.x);
    Vector3 f = Vector3::Unit(forward);
    Vector3 r = Vector3::Unit(Vector3::Cross(up, f));
    Vector3 u = Vector3::Cross(f, r);
    Math::Matrix4x4f matrix;
    SetSceneRow(matrix, 0, r.x, u.x, f.x, 0);
    SetSceneRow(matrix, 1, r.y, u.y, f.y, 0);
    SetSceneRow(matrix, 2, r.z, u.z, f.z, 0);
    Vector3 translation(-Vector3::Dot(position, r), -Vector3::Dot(position, u), -Vector3::Dot(position, f));
    SetSceneRow(matrix, 3, translation.x, translation.y, translation.z, 1);
    Math::Matrix4x4f copy, inverse;
    memcpy(copy.m, matrix.m, sizeof(copy.m));
    _ReadWriteBarrier();
    reinterpret_cast<Math::Matrix4x4f *>(this)->Inverse(inverse.m, copy.m);
    camera->setCameraToCellMatrix(&inverse);
    float nearPlane = cam->GetNear() < 9.999999747378752e-05 ? 0.0001f : cam->GetNear();
    float farPlane = cam->GetFar() < DAT_00AE7D48 ? 10.0f : cam->GetFar();
    typedef Math::Matrix4x4f *(__thiscall * GetProjection)(ICameraInternal *, Math::Matrix4x4f *);
    Math::Matrix4x4f *projection = reinterpret_cast<GetProjection>((*reinterpret_cast<void ***>(cam))[34])(cam, &copy);
    float width = (nearPlane + nearPlane) / projection->m[0];
    float height = (nearPlane + nearPlane) /
                   reinterpret_cast<GetProjection>((*reinterpret_cast<void ***>(cam))[34])(cam, &copy)->m[5];
    Umbra::Frustum frustum;
    // Slots 27 and 28 return the orthographic flag and camera in the game ABI.
    typedef bool(__thiscall * IsOrthographic)(ICameraInternal *);
    typedef float *(__thiscall * GetOrthographicCamera)(ICameraInternal *);
    if (reinterpret_cast<IsOrthographic>((*reinterpret_cast<void ***>(cam))[27])(cam))
    {
        float *p = reinterpret_cast<GetOrthographicCamera>((*reinterpret_cast<void ***>(cam))[28])(cam);
        frustum.orthographic = 1;
        frustum.left = p[0x140 / 4];
        frustum.right = p[0x144 / 4];
        frustum.top = p[0x148 / 4];
        frustum.bottom = p[0x14c / 4];
        frustum.farPlane = (float)fabs(p[0x134 / 4]);
        frustum.nearPlane = (float)fabs(p[0x130 / 4]);
    }
    else
    {
        frustum.orthographic = 0;
        frustum.left = (float)(-width * 0.5);
        frustum.right = (float)(width * 0.5);
        frustum.top = (float)(height * 0.5);
        frustum.bottom = (float)(-height * 0.5);
        frustum.nearPlane = nearPlane;
        frustum.farPlane = farPlane;
    }
    camera->setFrustum(&frustum);
    int flags = 0;
    if (g_rendererSceneEnabled)
        flags = 3;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    camera->setParameters(graphics->unk40(), g_graphics->unk3C(flags, 1.0f, 1.0f));
}
