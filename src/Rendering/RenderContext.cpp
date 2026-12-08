// The original translation unit of the object 0x00465F20..0x004662A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"
#include "Math/PointUA4f.h"

extern Renderer::RenderContext g_viewState;

#include "Math/Vector3f.h"

// From src/Rendering/0x00465F20_Renderer_RenderContext_GetViewMatrix.cpp
// FUNCTION: 0x00465F20
int *Renderer::RenderContext::GetViewMatrix()
{
    return reinterpret_cast<int *>(&viewMatrix);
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
        Math::Vector4f neg;
        Math::Matrix4x4f tr;
        Math::Matrix4x4f m;
        float saved = cameraPos.w;
        m.row[0] = viewMatrix.row[0];
        m.row[1] = viewMatrix.row[1];
        m.row0.w = 0.0f;
        m.row[2] = viewMatrix.row[2];
        m.row1.w = 0.0f;
        m.row[3] = viewMatrix.row[3];
        m.row2.w = 0.0f;
        Math::Matrix4x4f *t = m.Transpose(&tr);
        m.row[0] = t->row[0];
        m.row[1] = t->row[1];
        m.row[2] = t->row[2];
        m.row[3] = t->row[3];
        float *v = viewMatrix.m;
        Math::Vector4f *pos = &cameraPos;
        pos->x = v[3];
        pos->y = v[7];
        pos->z = v[11];
        pos->w = v[15];
        neg.x = -pos->x;
        neg.y = -pos->y;
        neg.z = -pos->z;
        neg.w = *(volatile float *)&pos->w;
        if (pos != &neg)
        {
            *pos = neg;
        }
        Math::Vector4f *p =
            reinterpret_cast<Math::Vector4f *>(Math::Matrix4x4f::MultiplyVector4(&neg.x, m.Floats(), &pos->x));
        if (pos != p)
        {
            *pos = *p;
        }
        Math::Vector4f *d = Math::Vector4f::DivideXYZ(&neg, pos, cameraPos.w);
        if (pos != d)
        {
            *pos = *d;
        }
        cameraPositionValid = true;
        cameraPos.w = saved;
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
