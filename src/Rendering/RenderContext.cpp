// The original translation unit of the object 0x00465F20..0x004662A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"
#include "Math/PointUA4f.h"

extern Renderer::RenderContext g_viewState;

#include "Math/Vector3f.h"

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
        *pos = *reinterpret_cast<Math::Vector4f *>(Math::Matrix4x4f::MultiplyVector4(&negated.x, rotation.m, &pos->x));
        *pos = *Math::Vector4f::DivideXYZ(&negated, pos, cameraPos.w);
        cameraPositionValid = true;
        cameraPos.w = savedW;
    }
    return &cameraPos;
}

// From src/Rendering/0x004660D0_Renderer_RenderContext_SetViewMatrix.cpp
// FUNCTION: 0x004660D0
void Renderer::RenderContext::SetViewMatrix(void *matrix)
{
    this->cameraPositionValid = false;
    const Math::Matrix4x4f *src = static_cast<const Math::Matrix4x4f *>(matrix);
    this->viewMatrix.row[0] = src->row[0];
    this->viewMatrix.row[1] = src->row[1];
    this->viewMatrix.row[2] = src->row[2];
    this->viewMatrix.row[3] = src->row[3];
}

// From src/Rendering/0x00466120_Renderer_RenderContext_RenderContext.cpp
// FUNCTION: 0x00466120
Renderer::RenderContext::RenderContext()
{
    const Math::Matrix4x4f *m = Math::Matrix4x4f::GetIdentity();
    projection.row[0] = m->row[0];
    projection.row[1] = m->row[1];
    projection.row[2] = m->row[2];
    projection.row[3] = m->row[3];

    m = Math::Matrix4x4f::GetIdentity();
    objectMatrix.row[0] = m->row[0];
    objectMatrix.row[1] = m->row[1];
    objectMatrix.row[2] = m->row[2];
    objectMatrix.row[3] = m->row[3];

    m = Math::Matrix4x4f::GetIdentity();
    partMatrix.row[0] = m->row[0];
    partMatrix.row[1] = m->row[1];
    partMatrix.row[2] = m->row[2];
    partMatrix.row[3] = m->row[3];

    float *values = ambientColor;
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;

    {
        int *s = (int *)&Math::PointUA4f::GetOne();
        int *d = (int *)&externalColor;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }

    flipbookCoord = 0.0f;
    drawnObject = 0;
    probe = 0;
    speedTreeInstance = 0;

    m = Math::Matrix4x4f::GetIdentity();
    viewMatrix.row[0] = m->row[0];
    viewMatrix.row[1] = m->row[1];
    viewMatrix.row[2] = m->row[2];
    viewMatrix.row[3] = m->row[3];

    cameraPos.Math::Vector4f::Vector4f(0.0f, 0.0f, 0.0f, 1.0f);
    cameraPositionValid = false;
}

namespace Endian
{
void SwapUInt32Array(void *data, unsigned int count);
}
