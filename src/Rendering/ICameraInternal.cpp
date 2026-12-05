// The original translation unit of the object 0x004655A0..0x00465F20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/ICameraInternal.h"
#include "Math/Vector3f.h"
#include <vector>
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/SubmissionQueueProgram.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Math/Vector3.h"

int g_lastProjectedScreenX;

int g_lastProjectedScreenY;

namespace Graphics
{
struct SubmitDriver
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void SetViewport(void *viewport);
};

} // namespace Graphics

#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

// FUNCTION: 0x004655A0
const ECBase::ECString *Renderer::ICameraInternal::GetName()
{
    return &name;
}

// From src/Rendering/0x004655B0_Renderer_ICameraInternal_SetViewport.cpp
// FUNCTION: 0x004655B0
void Renderer::ICameraInternal::SetViewport(int x, int y, int width, int height)
{
    if (width < 1)
    {
        width = 1;
    }
    if (height < 1)
    {
        height = 1;
    }
    viewport->slot1(x, y, width, height, 0.0f, 1.0f);
}

// From src/Rendering/0x00465600_Renderer_ICameraInternal_ApplyViewport.cpp
// FUNCTION: 0x00465600
void Renderer::ICameraInternal::ApplyViewport()
{
    FrameBufferEffects::OnResize(viewport->Width(), viewport->Height(), viewport->GetWidth(), viewport->GetHeight(), 0);
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    mgr->GetCurrentDriver()->ApplyViewport(viewport);
}

// From src/Rendering/0x00465670_Renderer_ICameraInternal_SetNearFar.cpp
// FUNCTION: 0x00465670
void Renderer::ICameraInternal::SetNearFar(float nearValue, float farValue)
{
    dirty = 1;
    nearDistance = nearValue;
    farDistance = farValue;
}

// From src/Rendering/0x00465690_Renderer_ICameraInternal_SetFloat138.cpp
// FUNCTION: 0x00465690
void Renderer::ICameraInternal::SetFloat138(float value)
{
    field138 = value;
}

// From src/Rendering/0x004656A0_Renderer_ICameraInternal_GetFloat138.cpp
// FUNCTION: 0x004656A0
float Renderer::ICameraInternal::GetFloat138()
{
    return unk138;
}

// From src/Rendering/0x004656B0_Renderer_ICameraInternal_GetFloat13C.cpp
// FUNCTION: 0x004656B0
float Renderer::ICameraInternal::GetFloat13C()
{
    return unk13C;
}

// From src/Rendering/0x004656C0_Renderer_ICameraInternal_SetFloat13C.cpp
// FUNCTION: 0x004656C0
void Renderer::ICameraInternal::SetFloat13C(float value)
{
    unk13C = value;
}

// From src/Rendering/0x004656D0_Renderer_ICameraInternal_GetOrientation.cpp
// FUNCTION: 0x004656D0
void *Renderer::ICameraInternal::GetOrientation(float *outQuat)
{
    return view.ToQuaternion(outQuat, 1.0f);
}

// From src/Rendering/0x004656F0_Renderer_ICameraInternal_GetSubmissionQueue.cpp
// FUNCTION: 0x004656F0
Renderer::SubmissionQueue *Renderer::ICameraInternal::GetSubmissionQueue(int a0)
{
    return queue;
}

// From src/Rendering/0x00465700_Renderer_ICameraInternal_ProjectToScreenInt.cpp
// FUNCTION: 0x00465700
void Renderer::ICameraInternal::ProjectToScreenInt(float *world, int *x, int *y, char *inFront)
{
    ProjectToScreen(world, (float *)&inFront, (float *)&world, inFront);
    *x = (int)*(float *)&inFront;
    *y = (int)*(float *)&world;
    g_lastProjectedScreenX = *x;
    g_lastProjectedScreenY = *y;
}

// From src/Rendering/0x00465750_Renderer_ICameraInternal_GetNear.cpp
// FUNCTION: 0x00465750
float Renderer::ICameraInternal::GetNear()
{
    return nearDistance;
}

// From src/Rendering/0x00465760_Renderer_ICameraInternal_GetFar.cpp
// FUNCTION: 0x00465760
float Renderer::ICameraInternal::GetFar()
{
    return farDistance;
}

// Take the address of the inline accessor to emit its COMDAT.
// FUNCTION: 0x00465770 Vector3f::Zero
extern __declspec(selectany) const Vector3f &(*const g_vector3fZeroEntry)() = &Vector3f::Zero;

// From src/Rendering/0x004655A0_Renderer_ICameraInternal_GetName.cpp
// The inline destructor of the camera base: its out-of-line copy is emitted
// with the ICamera vftable that the constructor builds.
// FUNCTION: 0x004657A0 Graphics::ICamera::~ICamera

// From src/Rendering/0x004657D0_Renderer_ICameraInternal_ICameraInternal.cpp
// FUNCTION: 0x004657D0
Renderer::ICameraInternal::~ICameraInternal()
{
    if (queue)
    {
        delete queue;
    }
    ((Graphics::SubmitDriver *)Graphics::GetSubmitDriver())->SetViewport(viewport);
}

// From src/Rendering/0x00465850_Renderer_ICameraInternal_SetVec120.cpp
// FUNCTION: 0x00465850
void Renderer::ICameraInternal::SetVec120(float *color)
{
    __m128 v = _mm_load_ps(color);
    _mm_store_ps(reinterpret_cast<float *>(&vec120), v);
}

// From src/Rendering/0x00465870_Renderer_ICameraInternal_GetVec120.cpp
// FUNCTION: 0x00465870
float *Renderer::ICameraInternal::GetVec120()
{
    return &f120;
}

// From
// src/Rendering/0x00465880_Renderer_ICameraInternal_SetPositionOrientation.cpp
// FUNCTION: 0x00465880
void Renderer::ICameraInternal::SetPositionOrientation(float *position, float *rotation)
{
    float negPos[4];
    Math::Matrix4x4f trans;
    Math::Matrix4x4f rot;
    Math::Matrix4x4f prod;
    negPos[0] = -position[0];
    negPos[1] = -position[1];
    negPos[2] = -position[2];
    Math::Matrix4x4f::FromTranslation(trans.m, negPos);
    Math::Matrix4x4f::FromQuaternion(rot.m, rotation);
    Math::Matrix4x4f *m = Math::Matrix4x4f::Multiply(&prod, &rot, &trans);
    view = *m;
    float *r = view.InverseRigid(prod.m);
    cameraToWorld = *(Math::Matrix4x4f *)r;
    GetPosition(cachedPosition);
}

// From src/Rendering/0x00465960_Renderer_ICameraInternal_SetViewMatrix.cpp
// FUNCTION: 0x00465960
void Renderer::ICameraInternal::SetViewMatrix(float *matrix)
{
    __m128 *src = (__m128 *)matrix;
    Math::Matrix4x4f *v = &view;
    v->row[0] = src[0];
    v->row[1] = src[1];
    v->row[2] = src[2];
    v->row[3] = src[3];
    Math::Matrix4x4fBuf inv;
    __m128 *r = (__m128 *)v->InverseRigid(inv.v);
    Math::Matrix4x4f *c = &cameraToWorld;
    c->row[0] = r[0];
    c->row[1] = r[1];
    c->row[2] = r[2];
    c->row[3] = r[3];
    GetPosition(cachedPosition);
}

// From
// src/Rendering/0x004659E0_Renderer_ICameraInternal_SetProjectionMatrix.cpp
// FUNCTION: 0x004659E0
void Renderer::ICameraInternal::SetProjectionMatrix(const Math::Matrix4x4f *matrix)
{
    projection.row[0] = matrix->row[0];
    projection.row[1] = matrix->row[1];
    projection.row[2] = matrix->row[2];
    projection.row[3] = matrix->row[3];
    dirty = 0;
}

// From src/Rendering/0x00465A20_Renderer_ICameraInternal_GetPosition.cpp
// FUNCTION: 0x00465A20
void *Renderer::ICameraInternal::GetPosition(float *out)
{
    float a = cameraToWorld.m[11];
    float b = cameraToWorld.m[7];
    out[0] = cameraToWorld.m[3];
    out[1] = b;
    out[2] = a;
    return out;
}

// From src/Rendering/0x00465A60_Renderer_ICameraInternal_GetForward.cpp
// FUNCTION: 0x00465A60
void *Renderer::ICameraInternal::GetForward(float *out)
{
    float fVar1 = cameraToWorld.m[10];
    float fVar2 = cameraToWorld.m[6];
    *out = -cameraToWorld.m[2];
    out[1] = -fVar2;
    out[2] = -fVar1;
    return out;
}

// From
// src/Rendering/0x00465AA0_Renderer_ICameraInternal_GetProjectionMatrix.cpp
// FUNCTION: 0x00465AA0
Math::Matrix4x4f Renderer::ICameraInternal::GetProjectionMatrix()
{
    if (dirty)
    {
        BuildProjection();
        dirty = 0;
    }
    Math::Matrix4x4f result;
    result = projection;
    return result;
}

// From src/Rendering/0x00465AF0_Renderer_ICameraInternal_GetViewMatrix.cpp
// FUNCTION: 0x00465AF0
float *Renderer::ICameraInternal::GetViewMatrix(float *out)
{
    __m128 *o = (__m128 *)out;
    __declspec(align(16)) __m128 tmp;
    tmp = view.row[0];
    o[0] = tmp;
    tmp = view.row[1];
    o[1] = tmp;
    tmp = view.row[2];
    o[2] = tmp;
    tmp = view.row[3];
    o[3] = tmp;
    return out;
}

// From src/Rendering/0x00465B30_Renderer_ICameraInternal_GetUp.cpp
// FUNCTION: 0x00465B30
void *Renderer::ICameraInternal::GetUp(float *out)
{
    float e4 = cameraToWorld.m[9];
    float d4 = cameraToWorld.m[5];
    out[0] = cameraToWorld.m[1];
    out[1] = d4;
    out[2] = e4;
    return out;
}

// From src/Rendering/0x00465B70_Renderer_ICameraInternal_GetRight.cpp
// FUNCTION: 0x00465B70
void *Renderer::ICameraInternal::GetRight(float *out)
{
    float a = cameraToWorld.m[8];
    float b = cameraToWorld.m[4];
    *out = cameraToWorld.m[0];
    out[1] = b;
    out[2] = a;
    return out;
}

// From src/Rendering/0x00465BB0_Renderer_ICameraInternal_ProjectToScreen.cpp
// FUNCTION: 0x00465BB0
void Renderer::ICameraInternal::ProjectToScreen(float *world, float *x, float *y, char *inFront)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    int tmp[4];
    Math::Vector4f *r = (Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4((float *)tmp, view.m, world);
    if (&v != r)
    {
        v = *r;
    }
    if (dirty != 0)
    {
        BuildProjection();
        dirty = 0;
    }
    r = (Math::Vector4f *)Math::Matrix4x4f::MultiplyVector4((float *)tmp, projection.m, &v.x);
    if (&v != r)
    {
        v = *r;
    }
    float zero = 0.0f;
    int front = (v.z >= zero);
    *inFront = (char)front;
    v.NormalizeW();
    int w = viewport->GetWidth();
    double dw = w;
    *x = (v.x * 0.5 + 0.5) * dw;
    int h = viewport->GetHeight();
    double dh = h;
    *y = (0.5 - v.y * 0.5) * dh;
}

// From
// src/Rendering/0x00465D00_Renderer_ICameraInternal_LoadSubmissionProgram.cpp
// FUNCTION: 0x00465D00
void Renderer::ICameraInternal::LoadSubmissionProgram()
{
    SubmissionQueueProgram *p = static_cast<SubmissionQueueProgram *>(queue);
    if (p)
    {
        int kind = p->kind;
        if (kind == 1)
        {
            ECBase::ECString name(g_graphics->strD0);
            if (!name.empty())
            {
                SubmissionQueueProgram *q = static_cast<SubmissionQueueProgram *>(queue);
                q->Load(&name, true);
            }
        }
    }
}

// From src/Rendering/0x00465DA0_Renderer_ICameraInternal_ICameraInternal.cpp
// FUNCTION: 0x00465DA0
Renderer::ICameraInternal::ICameraInternal(const ECBase::ECString &nm, int queueType)
    : f10(0.0f), f14(0.0f), f18(0.0f), f20(0.0f), f24(0.0f), f28(0.0f), f2c(1.0f), projectionDirty(true), name(nm)
{
    const Vector3 &zv = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
    f120 = zv.x;
    f124 = zv.y;
    f128 = zv.z;
    nearDistance = 0.001f;
    farDistance = 1000.0f;
    f138 = 0.0f;
    f13c = 0.0f;
    queue = static_cast<SubmissionQueue *>(SubmissionQueue::Create(queueType));
    LoadSubmissionProgram();
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    viewport = (Viewport *)mgr->GetCurrentDriver()->CreateViewport();
    SetViewport(0, 0, 1, 1);
    float q[4];
    q[0] = 0.0f;
    q[1] = 0.0f;
    q[2] = 0.0f;
    q[3] = 1.0f;
    SetPositionOrientation(const_cast<float *>(&reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x), q);
}

int Graphics::ICamera::vf68()
{
    return 3;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ICameraInternal::IsOrthogonal()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Renderer::ICameraInternal::IsPerspective()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Renderer::OrthogonalCamera *Renderer::ICameraInternal::AsOrthogonalCamera()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Renderer::PerspectiveCamera *Renderer::ICameraInternal::AsPerspectiveCamera()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::ISceneInstance *Graphics::ICamera::CreateGuiScene()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::ISceneInstance *Graphics::ICamera::GetScene()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::ICamera::SetScene(Graphics::ISceneInstance *)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Graphics::ICamera::SetNearFar(float, float)
{
}

// the exe folds this trivial body with Stub::ReturnZero_4 (0x009BD510)
Renderer::SubmissionQueue *Graphics::ICamera::GetSubmissionQueue(int)
{
    return 0;
}

// the exe folds this trivial body with Stub::SetDword_0x8 (0x0041CD70)
void Renderer::ICameraInternal::SetSubmissionQueue(SubmissionQueue *q)
{
    queue = q;
}

// folded in the exe with GFxSpriteDef::GetWidth (0x0096BDE0)
float Graphics::ICamera::GetAspectRatio()
{
    return 1.0f;
}
