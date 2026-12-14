#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/SceneCamera.h"
#include "Renderer/PerspectiveCamera.h"
#include "Renderer/OrthogonalCamera.h"

// FUNCTION: 0x00537710
void GraphicsStructures::SceneCamera::SetViewport(int x, int y, int width, int height)
{
    this->innerCamera->SetViewport(x, y, width, height);
    if (this->scene != 0)
    {
        Graphics::ICamera *target = this->scene->GetCamera();
        if (target != 0)
        {
            target->SetViewport(x, y, width, height);
        }
    }
}

// FUNCTION: 0x00537760
void GraphicsStructures::SceneCamera::SetFieldOfView(float fov)
{
    this->innerCamera->SetFieldOfView(fov);
}

// FUNCTION: 0x00537780
void GraphicsStructures::SceneCamera::SetNearFar(float nearPlane, float farPlane)
{
    this->innerCamera->SetNearFar(nearPlane, farPlane);
}

// FUNCTION: 0x005377A0
float *GraphicsStructures::SceneCamera::GetPosition(float *out)
{
    return this->innerCamera->GetPosition(out);
}

// FUNCTION: 0x005377B0
Quaternion *GraphicsStructures::SceneCamera::GetOrientation(Quaternion *out)
{
    return this->innerCamera->GetOrientation(out);
}

// FUNCTION: 0x005377C0
float GraphicsStructures::SceneCamera::GetFar()
{
    return this->innerCamera->GetFar();
}

// FUNCTION: 0x005377D0
void GraphicsStructures::SceneCamera::SetFloat138(float value)
{
    this->innerCamera->SetFloat138(value);
}

// FUNCTION: 0x005377F0
void GraphicsStructures::SceneCamera::SetFloat13C(float value)
{
    this->innerCamera->SetFloat13C(value);
}

// FUNCTION: 0x00537810
float GraphicsStructures::SceneCamera::GetFloat138()
{
    return this->innerCamera->GetFloat138();
}

// FUNCTION: 0x00537820
float *GraphicsStructures::SceneCamera::GetForward(float *out)
{
    return this->innerCamera->GetForward(out);
}

// FUNCTION: 0x00537830
float *GraphicsStructures::SceneCamera::GetUp(float *out)
{
    return this->innerCamera->GetUp(out);
}

// FUNCTION: 0x00537840
float *GraphicsStructures::SceneCamera::GetRight(float *out)
{
    return this->innerCamera->GetRight(out);
}

// FUNCTION: 0x00537850
void GraphicsStructures::SceneCamera::ProjectToScreenInt(const Math::Vector4f &worldPoint, long *outX, long *outY,
                                                         char *inFront)
{
    this->innerCamera->ProjectToScreenInt(worldPoint, outX, outY, inFront);
}

// FUNCTION: 0x00537860
void GraphicsStructures::SceneCamera::ProjectToScreen(const Math::Vector4f &worldPoint, float *outX, float *outY,
                                                      char *outClipZNotNegative)
{
    this->innerCamera->ProjectToScreen(worldPoint, outX, outY, outClipZNotNegative);
}

// FUNCTION: 0x00537870
void GraphicsStructures::SceneCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f *outNear,
                                                           Math::Vector4f *outFar)
{
    this->innerCamera->UnprojectScreenPoint(x, y, outNear, outFar);
}

// FUNCTION: 0x00537880
void GraphicsStructures::SceneCamera::GetFrustumCorners(Vector3f *outCorners)
{
    this->innerCamera->GetFrustumCorners(outCorners);
}

// FUNCTION: 0x00537890
Renderer::SubmissionQueue *GraphicsStructures::SceneCamera::GetSubmissionQueue(int which)
{
    if (which == 0)
    {
        if (this->innerCamera != 0)
        {
            return this->innerCamera->GetSubmissionQueue(0);
        }
    }
    else if (which == 1 && this->sceneCamera != 0)
    {
        return this->sceneCamera->GetSubmissionQueue(1);
    }
    return 0;
}

// FUNCTION: 0x005378E0
Graphics::ISceneInstance *GraphicsStructures::SceneCamera::CreateGuiScene()
{
    this->sceneCamera = new Renderer::OrthogonalCamera(this->name + L"_GUI", 0);
    ((Renderer::OrthogonalCamera *)this->sceneCamera)->SetBounds(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 50.0f);
    this->scene = Graphics::ISceneInstance::Create(true);
    this->scene->SetCamera(this->sceneCamera, false, true);
    this->ownsScene = 1;
    return this->scene;
}

// FUNCTION: 0x005379E0
void GraphicsStructures::SceneCamera::SetScene(Graphics::ISceneInstance *scene)
{
    this->scene = scene;
    this->sceneCamera = scene->GetCamera();
}

// FUNCTION: 0x00537A00
GraphicsStructures::SceneCamera::SceneCamera(const ECBase::ECString &n, bool applyAspectCorrection, int orthogonal)
    : name(n), shakeOffset(Vector3f::Zero())
{
    ownsScene = false;
    scene = 0;
    sceneCamera = 0;
    switch (orthogonal)
    {
    case 1:
        innerCamera = new Renderer::OrthogonalCamera(n + L"_3d", 1);
        break;
    default:
        innerCamera = new Renderer::PerspectiveCamera(n + L"_3d", applyAspectCorrection, 1);
        break;
    }
}

// FUNCTION: 0x00537B80
void GraphicsStructures::SceneCamera::SetVec120(float *value)
{
    shakeOffset.simd = _mm_load_ps(value);
}

// FUNCTION: 0x00537BA0
GraphicsStructures::SceneCamera::~SceneCamera()
{
    if (this->innerCamera != 0)
    {
        delete this->innerCamera;
    }
    if (this->ownsScene != 0)
    {
        if (this->sceneCamera != 0)
        {
            delete this->sceneCamera;
        }
        if (this->ownsScene != 0 && this->scene != 0)
        {
            Graphics::ISceneInstance::Destroy(this->scene);
        }
    }
}

// the exe folds this trivial body with Stub::ReturnTwo (0x004CCAE0)
int GraphicsStructures::SceneCamera::GetCameraType()
{
    return 2;
}

// the exe folds this forwarder with Stub::JumpMember4VirtualSlot1 (0x004694F0)
void GraphicsStructures::SceneCamera::SetPositionOrientation(const float *position, const float *rotation)
{
    this->innerCamera->SetPositionOrientation(position, rotation);
}

// the exe folds this trivial body with Stub::GetAddress_0x30 (0x0050FC90)
float *GraphicsStructures::SceneCamera::GetVec120()
{
    return &this->shakeOffset.x;
}

// the exe folds this trivial body with Stub::GetAddress_0x8 (0x004F9390)
const ECBase::ECString *GraphicsStructures::SceneCamera::GetName()
{
    return &this->name;
}

// the exe folds this trivial body with Stub::GetDword_0x28 (0x0055CBD0)
Graphics::ISceneInstance *GraphicsStructures::SceneCamera::GetScene()
{
    return this->scene;
}

// folded in the exe with 0x00A21F40
void GraphicsStructures::SceneCamera::GetFrustumPlanes(Math::Plane *planesOut)
{
    this->innerCamera->GetFrustumPlanes(planesOut);
}

// folded in the exe with 0x00A22060
float GraphicsStructures::SceneCamera::GetAspectRatio()
{
    return this->innerCamera->GetAspectRatio();
}
