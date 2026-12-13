// The original translation unit of the object 0x00465F20..0x004662A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"
#include "Math/PointUA4f.h"
#include <string.h>

extern Renderer::RenderContext g_viewState;

// From src/Rendering/0x00465F20_Renderer_RenderContext_GetViewMatrix.cpp
// FUNCTION: 0x00465F20
Math::Matrix4x4f *Renderer::RenderContext::GetViewMatrix()
{
    return &viewMatrix;
}

// From
// src/Rendering/0x00465F30_Renderer_RenderContext_SetCurrentShaderParam.cpp
// FUNCTION: 0x00465F30
void Renderer::RenderContext::SetCurrentShaderParam(void *param)
{
    this->currentShaderParam = param;
}

// From
// src/Rendering/0x00465F40_Renderer_RenderContext_GetCurrentShaderParam.cpp
// FUNCTION: 0x00465F40
void *Renderer::RenderContext::GetCurrentShaderParam()
{
    return currentShaderParam;
}

// From src/Rendering/0x00465F50_Renderer_RenderContext_GetCameraPosition.cpp
// FUNCTION: 0x00465F50
Math::Vector4f *Renderer::RenderContext::GetCameraPosition()
{
    if (!cameraPositionValid)
    {
        float savedW = cameraPos.w;
        Math::Matrix4x4f rotation;
        rotation = viewMatrix;
        rotation.row0.w = 0.0f;
        rotation.row1.w = 0.0f;
        rotation.row2.w = 0.0f;
        Math::Matrix4x4f transposed;
        rotation = *rotation.Transpose(&transposed);
        Math::Vector4f *pos = &cameraPos;
        pos->x = viewMatrix.m03;
        pos->y = viewMatrix.m13;
        pos->z = viewMatrix.m23;
        pos->w = viewMatrix.m33;
        const Math::Vector4f &position = cameraPos;
        Math::Vector4f negated;
        negated.x = -position.x;
        negated.y = -position.y;
        negated.z = -position.z;
        negated.w = position.w;
        *pos = negated;
        *pos = *Math::Matrix4x4f::MultiplyVector4(&negated, rotation, *pos);
        *pos = *Math::Vector4f::DivideXYZ(&negated, pos, cameraPos.w);
        cameraPositionValid = true;
        cameraPos.w = savedW;
    }
    return &cameraPos;
}

// FUNCTION: 0x004660D0
void Renderer::RenderContext::SetViewMatrix(const Math::Matrix4x4f &matrix)
{
    cameraPositionValid = false;
    viewMatrix = matrix;
}

// ApplyCamera passes the context to 0x004656C0. GetCameraPosition preserves this component.
void Renderer::RenderContext::SetCameraPositionW(float value)
{
    cameraPos.w = value;
}

// From src/Rendering/0x00466120_Renderer_RenderContext_RenderContext.cpp
// FUNCTION: 0x00466120
Renderer::RenderContext::RenderContext()
{
    projection = *Math::Matrix4x4f::GetIdentity();
    objectMatrix = *Math::Matrix4x4f::GetIdentity();
    partMatrix = *Math::Matrix4x4f::GetIdentity();

    ambientColor[0] = 0.0f;
    ambientColor[1] = 0.0f;
    ambientColor[2] = 0.0f;
    ambientColor[3] = 0.0f;

    Math::Vector4f &color = externalColor;
    memcpy(&color, &Math::PointUA4f::GetOne(), sizeof(color));

    flipbookCoord = 0.0f;
    drawnObject = 0;
    currentNode = 0;
    speedTreeInstance = 0;

    viewMatrix = *Math::Matrix4x4f::GetIdentity();

    Math::Vector4f &camera = cameraPos;
    SetXYZ(camera, 0.0f, 0.0f, 0.0f);
    camera.w = 1.0f;
    cameraPositionValid = false;
}
