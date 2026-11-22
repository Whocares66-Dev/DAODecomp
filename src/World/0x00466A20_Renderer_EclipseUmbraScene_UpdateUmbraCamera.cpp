#include <windows.h>
#include <math.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct __declspec(align(16)) Vector3 {
    float x,y,z;
    __forceinline Vector3() {}
    __forceinline Vector3(float a,float b,float c):x(a),y(b),z(c) {}
    static __forceinline float* UnitX();
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static __forceinline Vector3 Unit(const Vector3& v) { Vector3 result; Normalized(&result,&v); return result; }
    static __forceinline float Dot(const Vector3& a,const Vector3& b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
    static __forceinline Vector3 Cross(const Vector3& a,const Vector3& b) { return Vector3(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x); }
};
__forceinline float* Vector3::UnitX() {
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard&1)==0) {
        s_guard |= 1;
        s_vector.x=1.0f; s_vector.y=0.0f; s_vector.z=0.0f;
    }
    return &s_vector.x;
}
void Vector3::Normalized(Vector3* __restrict out,const Vector3* v) {
    float lenSq=v->x*v->x+v->y*v->y+v->z*v->z;
    if (lenSq<=0.000001f) {
        float* u=UnitX();
        out->x=u[0]; out->y=u[1]; out->z=u[2]; return;
    }
    float len=(float)sqrt((double)lenSq);
    float r=1.0f/len;
    out->x=v->x*r; out->y=v->y*r; out->z=v->z*r;
}
namespace Math {
struct __declspec(align(16)) Vector4f {
    float x,y,z,w;
    __forceinline Vector4f(float a,float b,float c,float d):x(a),y(b),z(c),w(d) {}
    __forceinline operator float*() { return &x; }
};
class __declspec(align(16)) Matrix4x4f {
public:
    void SetRow(unsigned int row,float* v);
    void Inverse(Matrix4x4f& out,const Matrix4x4f& in);
    struct Row { float x,y,z,w; } row0,row1,row2,row3;
};
}
namespace Umbra {
class Frustum {
public:
    Frustum();
    float left,right,top,bottom,nearPlane,farPlane;
    int orthographic;
};
class Camera {
public:
    void setCameraToCellMatrix(void* m);
    void setFrustum(Frustum* f);
    void setParameters(int a,int b);
};
}
namespace Renderer {
class ICameraInternal {
public:
    virtual void unk00()=0;
    virtual void unk04()=0;
    virtual void unk08()=0;
    virtual void unk0C()=0;
    virtual void unk10()=0;
    virtual void unk14()=0;
    virtual void unk18()=0;
    virtual void unk1C()=0;
    virtual void unk20()=0;
    virtual void unk24()=0;
    virtual void unk28()=0;
    virtual void GetForward(Vector3* out)=0;
    virtual void GetUp(Vector3* out)=0;
    virtual void unk34()=0;
    virtual void GetPosition(Vector3* out)=0;
    virtual void unk3C()=0;
    virtual float GetFar()=0;
    virtual void unk44()=0;
    virtual void unk48()=0;
    virtual void unk4C()=0;
    virtual void unk50()=0;
    virtual void unk54()=0;
    virtual void unk58()=0;
    virtual void unk5C()=0;
    virtual void unk60()=0;
    virtual void unk64()=0;
    virtual void unk68()=0;
    virtual bool unk6C()=0;
    virtual void* unk70()=0;
    virtual void unk74()=0;
    virtual void unk78()=0;
    virtual void unk7C()=0;
    virtual void unk80()=0;
    virtual void unk84()=0;
    virtual Math::Matrix4x4f* GetProjectionMatrix(Math::Matrix4x4f* out)=0;
    virtual void unk8C()=0;
    virtual void unk90()=0;
    virtual float GetNear()=0;
};
class EclipseUmbraScene {
public:
    void UpdateUmbraCamera(ICameraInternal* camera);
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[8];
    Umbra::Camera* camera;
};
}
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void unk00()=0;
    virtual void unk04()=0;
    virtual void unk08()=0;
    virtual void unk0C()=0;
    virtual void unk10()=0;
    virtual void unk14()=0;
    virtual void unk18()=0;
    virtual void unk1C()=0;
    virtual void unk20()=0;
    virtual void unk24()=0;
    virtual void unk28()=0;
    virtual void unk2C()=0;
    virtual void unk30()=0;
    virtual void unk34()=0;
    virtual void unk38()=0;
    virtual int unk3C(int flags,float a,float b)=0;
    virtual int unk40()=0;
};
}
extern Eclipse::IGraphicsInternal* g_graphics;
extern char g_rendererSceneEnabled;
extern const double DAT_00AE7D48;

// FUNCTION: 0x00466A20
void Renderer::EclipseUmbraScene::UpdateUmbraCamera(ICameraInternal* cam) {
    Vector3 forward(0,0,0);
    cam->GetForward(&forward);
    Vector3 up(0,0,0);
    cam->GetUp(&up);
    Vector3 position(0,0,0);
    cam->GetPosition(&position);
    Vector3 f=Vector3::Unit(forward);
    Vector3 r=Vector3::Unit(Vector3::Cross(up,f));
    Vector3 u=Vector3::Cross(f,r);
    Math::Matrix4x4f matrix;
    matrix.SetRow(0,Math::Vector4f(r.x,u.x,f.x,0));
    matrix.SetRow(1,Math::Vector4f(r.y,u.y,f.y,0));
    matrix.SetRow(2,Math::Vector4f(r.z,u.z,f.z,0));
    Vector3 translation(-Vector3::Dot(position,r),-Vector3::Dot(position,u),-Vector3::Dot(position,f));
    matrix.SetRow(3,Math::Vector4f(translation.x,translation.y,translation.z,1));
    Math::Matrix4x4f copy=matrix,inverse;
    _ReadWriteBarrier();
    reinterpret_cast<Math::Matrix4x4f*>(this)->Inverse(inverse,copy);
    camera->setCameraToCellMatrix(&inverse);
    float nearPlane=cam->GetNear()<9.999999747378752e-05?0.0001f:cam->GetNear();
    float farPlane=cam->GetFar()<DAT_00AE7D48?10.0f:cam->GetFar();
    Math::Matrix4x4f* projection=cam->GetProjectionMatrix(&copy);
    float width=(nearPlane+nearPlane)/((float*)projection)[0];
    float height=(nearPlane+nearPlane)/((float*)cam->GetProjectionMatrix(&copy))[5];
    Umbra::Frustum frustum;
    if (cam->unk6C()) {
        float* p=(float*)cam->unk70();
        frustum.orthographic=1;
        frustum.left=p[0x140/4]; frustum.right=p[0x144/4];
        frustum.top=p[0x148/4]; frustum.bottom=p[0x14c/4];
        frustum.farPlane=(float)fabs(p[0x134/4]); frustum.nearPlane=(float)fabs(p[0x130/4]);
    } else {
        frustum.orthographic=0;
        frustum.left=(float)(-width*0.5); frustum.right=(float)(width*0.5);
        frustum.top=(float)(height*0.5); frustum.bottom=(float)(-height*0.5);
        frustum.nearPlane=nearPlane; frustum.farPlane=farPlane;
    }
    camera->setFrustum(&frustum);
    int flags=0;
    if (g_rendererSceneEnabled) flags=3;
    Eclipse::IGraphicsInternal* graphics=g_graphics;
    camera->setParameters(graphics->unk40(),g_graphics->unk3C(flags,1.0f,1.0f));
}
