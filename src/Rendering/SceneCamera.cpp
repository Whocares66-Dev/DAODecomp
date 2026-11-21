#include "../../include/GraphicsStructures/SceneCamera.h"
namespace Renderer {
class OrthogonalCamera { int pad[0x150 / 4]; public: OrthogonalCamera(const std::wstring&, int); void SetBounds(float,float,float,float,float,float); };
class PerspectiveCamera { int pad[0x150 / 4]; public: PerspectiveCamera(const std::wstring&, bool, int); };
}
namespace Stub { void* __fastcall GetDword_0xC0(Graphics::ISceneInstance*); }
// From src/Rendering/0x00537710_GraphicsStructures_SceneCamera_SetViewport.cpp
// FUNCTION: 0x00537710
void GraphicsStructures::SceneCamera::SetViewport(int x, int y, int width, int height)
{
    this->innerCamera->SetViewport(x, y, width, height);
    if (this->scene != 0) {
        Graphics::IViewportTarget* target = this->scene->GetDword_0xC0();
        if (target != 0) {
            target->SetViewport(x, y, width, height);
        }
    }
}

// From src/Rendering/0x00537760_GraphicsStructures_SceneCamera_SetFieldOfView.cpp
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
void* GraphicsStructures::SceneCamera::GetPosition(void* out)
{
    return this->innerCamera->GetPosition(out);
}

// From src/Rendering/0x005377B0_GraphicsStructures_SceneCamera_GetOrientation.cpp
// FUNCTION: 0x005377B0
void* GraphicsStructures::SceneCamera::GetOrientation(void* out)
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
    this->innerCamera->Slot8(value);
}

// From src/Rendering/0x00537810_GraphicsStructures_SceneCamera_GetFloat138.cpp
// FUNCTION: 0x00537810
float GraphicsStructures::SceneCamera::GetFloat138()
{
    return this->innerCamera->GetFloat138();
}

// From src/Rendering/0x00537820_GraphicsStructures_SceneCamera_GetForward.cpp
// FUNCTION: 0x00537820
void* GraphicsStructures::SceneCamera::GetForward(void* out)
{
    return this->innerCamera->GetForward(out);
}

// From src/Rendering/0x00537830_GraphicsStructures_SceneCamera_GetUp.cpp
// FUNCTION: 0x00537830
void* GraphicsStructures::SceneCamera::GetUp(void* out)
{
    return this->innerCamera->GetUp(out);
}

// From src/Rendering/0x00537840_GraphicsStructures_SceneCamera_GetRight.cpp
// FUNCTION: 0x00537840
void* GraphicsStructures::SceneCamera::GetRight(void* out)
{
    return this->innerCamera->GetRight(out);
}

// From src/Rendering/0x00537850_GraphicsStructures_SceneCamera_ProjectToScreenInt.cpp
// FUNCTION: 0x00537850
int GraphicsStructures::SceneCamera::ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4)
{
    return this->innerCamera->ProjectToScreenInt(worldPoint, outX, outY, arg4);
}

// From src/Rendering/0x00537860_GraphicsStructures_SceneCamera_ProjectToScreen.cpp
// FUNCTION: 0x00537860
void GraphicsStructures::SceneCamera::ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative)
{
    this->innerCamera->ProjectToScreen(worldPoint, outX, outY, outClipZNotNegative);
}

// From src/Rendering/0x00537870_GraphicsStructures_SceneCamera_UnprojectScreenPoint.cpp
// FUNCTION: 0x00537870
void GraphicsStructures::SceneCamera::UnprojectScreenPoint(int x, int y, void* outNear, void* outFar)
{
    this->innerCamera->ScreenPointToRay(x, y, outNear, outFar);
}

// From src/Rendering/0x00537880_GraphicsStructures_SceneCamera_GetFrustumCorners.cpp
// FUNCTION: 0x00537880
void GraphicsStructures::SceneCamera::GetFrustumCorners(Math::Vector4f* outCorners)
{
    this->innerCamera->GetFrustumCorners(outCorners);
}

// From src/Rendering/0x00537890_GraphicsStructures_SceneCamera_GetSubmissionQueue.cpp
// FUNCTION: 0x00537890
void* GraphicsStructures::SceneCamera::GetSubmissionQueue(int which)
{
    if (which == 0) {
        if (this->innerCamera != 0) {
            return this->innerCamera->GetSubmissionQueue(0);
        }
    }
    else if (which == 1 && this->sceneCamera != 0) {
        return ((Graphics::ISceneInstance*)this->sceneCamera)->GetSubmissionQueue(1);
    }
    return 0;
}

// From src/Rendering/0x005378E0_GraphicsStructures_SceneCamera_CreateGuiScene.cpp
// FUNCTION: 0x005378E0
Graphics::ISceneInstance* GraphicsStructures::SceneCamera::CreateGuiScene()
{
    this->sceneCamera = (Graphics::ICamera*)new Renderer::OrthogonalCamera(this->name + L"_GUI", 0);
    ((Renderer::OrthogonalCamera*)this->sceneCamera)->SetBounds(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 50.0f);
    this->scene = Graphics::ISceneInstance::Create(true);
    this->scene->SetCamera(this->sceneCamera, false, true);
    this->ownsScene = 1;
    return this->scene;
}

// From src/Rendering/0x005379E0_GraphicsStructures_SceneCamera_SetScene.cpp
// FUNCTION: 0x005379E0
void GraphicsStructures::SceneCamera::SetScene(Graphics::ISceneInstance* scene)
{
    this->scene = scene;
    this->sceneCamera = (Graphics::ICamera*)Stub::GetDword_0xC0(scene);
}

// From src/Rendering/0x00537A00_GraphicsStructures_SceneCamera_SceneCamera.cpp
// FUNCTION: 0x00537A00
GraphicsStructures::SceneCamera::SceneCamera(const std::wstring* n, bool applyAspectCorrection, int orthogonal)
    : name(*n), vec120(Vector3::Zero())
{
    ownsScene = false;
    scene = 0;
    sceneCamera = 0;
    switch (orthogonal) {
    case 1:
        innerCamera = (GraphicsStructures::InnerCamera*)new Renderer::OrthogonalCamera(n->operator+(L"_3d"), 1);
        break;
    default:
        innerCamera = (GraphicsStructures::InnerCamera*)new Renderer::PerspectiveCamera(n->operator+(L"_3d"), applyAspectCorrection, 1);
        break;
    }
}

// From src/Rendering/0x00537B80_GraphicsStructures_SceneCamera_SetVec120.cpp
// FUNCTION: 0x00537B80
void GraphicsStructures::SceneCamera::SetVec120(const Math::Vector4f* value) {
    __m128 v = _mm_load_ps(&value->x);
    _mm_store_ps(&this->vec120.x, v);
}

// From src/Rendering/0x00537BA0_GraphicsStructures_SceneCamera_SceneCamera.cpp
// FUNCTION: 0x00537BA0
GraphicsStructures::SceneCamera::~SceneCamera()
{
    if (this->innerCamera != 0) {
        delete this->innerCamera;
    }
    if (this->ownsScene != 0) {
        if (this->sceneCamera != 0) {
            delete this->sceneCamera;
        }
        if (this->ownsScene != 0 && this->scene != 0) {
            Graphics::ISceneInstance::Destroy(this->scene);
        }
    }
}
