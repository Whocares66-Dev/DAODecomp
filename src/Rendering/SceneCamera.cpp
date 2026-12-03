#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/SceneCamera.h"
#include "Renderer/PerspectiveCamera.h"
#include "Renderer/OrthogonalCamera.h" // verified class header (tools/adopt.py)
// From src/Rendering/0x00537710_GraphicsStructures_SceneCamera_SetViewport.cpp
// FUNCTION: 0x00537710
void GraphicsStructures::SceneCamera::SetViewport(int x, int y, int width, int height)
{
    this->innerCamera->SetViewport(x, y, width, height);
    if (this->scene != 0)
    {
        Graphics::ICamera *target = (Graphics::ICamera *)this->scene->GetCamera();
        if (target != 0)
        {
            target->SetViewport(x, y, width, height);
        }
    }
}

// From
// src/Rendering/0x00537760_GraphicsStructures_SceneCamera_SetFieldOfView.cpp
// FUNCTION: 0x00537760
void GraphicsStructures::SceneCamera::SetFieldOfView(float fov)
{
    this->innerCamera->SetFieldOfView(fov);
}

// From src/Rendering/0x00537780_GraphicsStructures_SceneCamera_SetNearFar.cpp
// FUNCTION: 0x00537780
void GraphicsStructures::SceneCamera::SetNearFar(float nearPlane, float farPlane)
{
    this->innerCamera->SetNearFar(nearPlane, farPlane);
}

// From src/Rendering/0x005377A0_GraphicsStructures_SceneCamera_GetPosition.cpp
// FUNCTION: 0x005377A0
void *GraphicsStructures::SceneCamera::GetPosition(float *out)
{
    return this->innerCamera->GetPosition(out);
}

// From
// src/Rendering/0x005377B0_GraphicsStructures_SceneCamera_GetOrientation.cpp
// FUNCTION: 0x005377B0
void *GraphicsStructures::SceneCamera::GetOrientation(float *out)
{
    return this->innerCamera->GetOrientation(out);
}

// From src/Rendering/0x005377C0_GraphicsStructures_SceneCamera_GetFar.cpp
// FUNCTION: 0x005377C0
float GraphicsStructures::SceneCamera::GetFar()
{
    return this->innerCamera->GetFar();
}

// From src/Rendering/0x005377D0_GraphicsStructures_SceneCamera_SetFloat138.cpp
// FUNCTION: 0x005377D0
void GraphicsStructures::SceneCamera::SetFloat138(float value)
{
    this->innerCamera->SetFloat138(value);
}

// From src/Rendering/0x005377F0_GraphicsStructures_SceneCamera_SetFloat13C.cpp
// FUNCTION: 0x005377F0
void GraphicsStructures::SceneCamera::SetFloat13C(float value)
{
    this->innerCamera->SetFloat13C(value);
}

// From src/Rendering/0x00537810_GraphicsStructures_SceneCamera_GetFloat138.cpp
// FUNCTION: 0x00537810
float GraphicsStructures::SceneCamera::GetFloat138()
{
    return this->innerCamera->GetFloat138();
}

// From src/Rendering/0x00537820_GraphicsStructures_SceneCamera_GetForward.cpp
// FUNCTION: 0x00537820
void *GraphicsStructures::SceneCamera::GetForward(float *out)
{
    return this->innerCamera->GetForward(out);
}

// From src/Rendering/0x00537830_GraphicsStructures_SceneCamera_GetUp.cpp
// FUNCTION: 0x00537830
void *GraphicsStructures::SceneCamera::GetUp(float *out)
{
    return this->innerCamera->GetUp(out);
}

// From src/Rendering/0x00537840_GraphicsStructures_SceneCamera_GetRight.cpp
// FUNCTION: 0x00537840
void *GraphicsStructures::SceneCamera::GetRight(float *out)
{
    return this->innerCamera->GetRight(out);
}

// From
// src/Rendering/0x00537850_GraphicsStructures_SceneCamera_ProjectToScreenInt.cpp
// FUNCTION: 0x00537850
void GraphicsStructures::SceneCamera::ProjectToScreenInt(float *worldPoint, int *outX, int *outY, char *arg4)
{
    this->innerCamera->ProjectToScreenInt(worldPoint, outX, outY, arg4);
}

// From
// src/Rendering/0x00537860_GraphicsStructures_SceneCamera_ProjectToScreen.cpp
// FUNCTION: 0x00537860
void GraphicsStructures::SceneCamera::ProjectToScreen(float *worldPoint, float *outX, float *outY,
                                                      char *outClipZNotNegative)
{
    this->innerCamera->ProjectToScreen(worldPoint, outX, outY, outClipZNotNegative);
}

// From
// src/Rendering/0x00537870_GraphicsStructures_SceneCamera_UnprojectScreenPoint.cpp
// FUNCTION: 0x00537870
void GraphicsStructures::SceneCamera::UnprojectScreenPoint(int x, int y, Math::Vector4f *outNear,
                                                           Math::Vector4f *outFar)
{
    this->innerCamera->UnprojectScreenPoint(x, y, outNear, outFar);
}

// From
// src/Rendering/0x00537880_GraphicsStructures_SceneCamera_GetFrustumCorners.cpp
// FUNCTION: 0x00537880
void GraphicsStructures::SceneCamera::GetFrustumCorners(Math::Vector4f *outCorners)
{
    this->innerCamera->GetFrustumCorners(outCorners);
}

// From
// src/Rendering/0x00537890_GraphicsStructures_SceneCamera_GetSubmissionQueue.cpp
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

// From
// src/Rendering/0x005378E0_GraphicsStructures_SceneCamera_CreateGuiScene.cpp
// FUNCTION: 0x005378E0
Graphics::ISceneInstance *GraphicsStructures::SceneCamera::CreateGuiScene()
{
    this->sceneCamera = (Graphics::ICamera *)new Renderer::OrthogonalCamera(this->name + L"_GUI", 0);
    ((Renderer::OrthogonalCamera *)this->sceneCamera)->SetBounds(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 50.0f);
    this->scene = Graphics::ISceneInstance::Create(true);
    this->scene->SetCamera(this->sceneCamera, false, true);
    this->ownsScene = 1;
    return this->scene;
}

// From src/Rendering/0x005379E0_GraphicsStructures_SceneCamera_SetScene.cpp
// FUNCTION: 0x005379E0
void GraphicsStructures::SceneCamera::SetScene(Graphics::ISceneInstance *scene)
{
    this->scene = scene;
    this->sceneCamera = (Graphics::ICamera *)scene->GetCamera();
}

// From src/Rendering/0x00537A00_GraphicsStructures_SceneCamera_SceneCamera.cpp
// FUNCTION: 0x00537A00
GraphicsStructures::SceneCamera::SceneCamera(const ECBase::ECString *n, bool applyAspectCorrection, int orthogonal)
    : name(*n), vec120(reinterpret_cast<const Vector3 &>(Vector3f::Zero()))
{
    ownsScene = false;
    scene = 0;
    sceneCamera = 0;
    switch (orthogonal)
    {
    case 1:
        innerCamera = (Renderer::ICameraInternal *)new Renderer::OrthogonalCamera(n->operator+(L"_3d"), 1);
        break;
    default:
        innerCamera = (Renderer::ICameraInternal *)new Renderer::PerspectiveCamera(n->operator+(L"_3d"),
                                                                                   applyAspectCorrection, 1);
        break;
    }
}

// From src/Rendering/0x00537B80_GraphicsStructures_SceneCamera_SetVec120.cpp
// FUNCTION: 0x00537B80
void GraphicsStructures::SceneCamera::SetVec120(float *value)
{
    __m128 v = _mm_load_ps(value);
    _mm_store_ps(&this->vec120.x, v);
}

// From src/Rendering/0x00537BA0_GraphicsStructures_SceneCamera_SceneCamera.cpp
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
int GraphicsStructures::SceneCamera::vf68()
{
    return 2;
}

// the exe folds this forwarder with Stub::JumpMember4VirtualSlot1 (0x004694F0)
void GraphicsStructures::SceneCamera::SetPositionOrientation(float *position, float *rotation)
{
    this->innerCamera->SetPositionOrientation(position, rotation);
}

// the exe folds this trivial body with Stub::GetAddress_0x30 (0x0050FC90)
float *GraphicsStructures::SceneCamera::GetVec120()
{
    return &this->vec120.x;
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
void GraphicsStructures::SceneCamera::GetFrustumPlanes(void *planesOut)
{
    this->innerCamera->GetFrustumPlanes(planesOut);
}

// folded in the exe with 0x00A22060
float GraphicsStructures::SceneCamera::GetAspectRatio()
{
    return this->innerCamera->GetAspectRatio();
}
