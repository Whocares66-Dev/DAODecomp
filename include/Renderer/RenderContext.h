#pragma once
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"

#include <xmmintrin.h>
#include <stdlib.h>
namespace GraphicsStructures { class ObjectNode; }

using Math::Vector4f;

class ProbeSource;

namespace Graphics
{
class IRenderableNode;
}
namespace GraphicsStructures
{
class SpeedTreeInstance;
}

namespace Renderer
{
class RenderContext
{
  public:
    Math::Matrix4x4f *GetViewMatrix();
    void SetCurrentShaderParam(void *param);
    void *GetCurrentShaderParam();
    Vector4f *GetCameraPosition();
    void SetViewMatrix(const Math::Matrix4x4f &matrix);
    void SetCameraPositionW(float value); // folded with ICameraInternal::SetFloat13C at 0x004656C0
    RenderContext();
    ~RenderContext()
    {
    }
    Math::Matrix4x4f projection; // +0x0
    Math::Matrix4x4f objectMatrix; // +0x40
    Math::Matrix4x4f partMatrix; // +0x80
    float ambientColor[4];  // +0xC0
    Vector4f externalColor; // +0xD0
    float flipbookCoord;    // +0xE0
    GraphicsStructures::ObjectNode *drawnObject;      // +0xE4
    union {
        ProbeSource *probe;
        Graphics::IRenderableNode *currentNode; // the node being drawn (SubmissionQueueNULL::Render 0x00469530)
    }; // +0xE8
    GraphicsStructures::SpeedTreeInstance *speedTreeInstance; // +0xEC
    Math::Matrix4x4f viewMatrix; // +0xF0
    Math::Vector4f cameraPos; // +0x130
    bool cameraPositionValid; // +0x140
    char pad_0141[0x3];       // +0x141 unproven
    void *currentShaderParam; // +0x144
};
} // namespace Renderer
