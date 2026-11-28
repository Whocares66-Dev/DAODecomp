#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"

namespace Stub
{
void __cdecl NoOp();
}

namespace Stub
{
namespace Vector4One
{
extern Vector4f s_vector;
}
} // namespace Stub

namespace Stub
{
namespace Vector4One
{
extern int s_guard;
}
} // namespace Stub

extern Renderer::RenderContext g_viewState;

namespace Renderer
{
// FUNCTION: 0x0045B000
void *__cdecl GetViewState()
{
    return &g_viewState;
}
} // namespace Renderer

// From src/Rendering/0x00465F20_Renderer_RenderContext_GetViewMatrix.cpp
// FUNCTION: 0x00465F20
int *Renderer::RenderContext::GetViewMatrix()
{
    return reinterpret_cast<int *>(viewMatrix);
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
int Renderer::RenderContext::GetCurrentShaderParam()
{
    return reinterpret_cast<int>(currentShaderParam);
}

// From src/Rendering/0x00465F50_Renderer_RenderContext_GetCameraPosition.cpp
// FUNCTION: 0x00465F50
void *Renderer::RenderContext::GetCameraPosition()
{
    if (!cameraPositionValid)
    {
        Math::Vector4f neg;
        Math::Matrix4x4f tr;
        Math::Matrix4x4f m;
        float saved = cameraPos.w;
        *(__m128 *)&m.row0 = viewRows[0];
        *(__m128 *)&m.row1 = viewRows[1];
        m.row0.w = 0.0f;
        *(__m128 *)&m.row2 = viewRows[2];
        m.row1.w = 0.0f;
        *(__m128 *)&m.row3 = viewRows[3];
        m.row2.w = 0.0f;
        Math::Matrix4x4f *t = m.Transpose(&tr);
        *(__m128 *)&m.row0 = *(__m128 *)&t->row0;
        *(__m128 *)&m.row1 = *(__m128 *)&t->row1;
        *(__m128 *)&m.row2 = *(__m128 *)&t->row2;
        *(__m128 *)&m.row3 = *(__m128 *)&t->row3;
        float *v = (float *)viewRows;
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
        Math::Vector4f *d = (Math::Vector4f *)Math::Vector4f::DivideXYZ(&neg, pos, cameraPos.w);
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
    __m128 *src = (__m128 *)matrix;
    this->viewMatrix[0] = src[0];
    this->viewMatrix[1] = src[1];
    this->viewMatrix[2] = src[2];
    this->viewMatrix[3] = src[3];
}

// From src/Rendering/0x00466120_Renderer_RenderContext_RenderContext.cpp
// FUNCTION: 0x00466120
Renderer::RenderContext::RenderContext()
{
    __m128 *m = (__m128 *)Math::Matrix4x4f::GetIdentity();
    projection[0] = m[0];
    projection[1] = m[1];
    projection[2] = m[2];
    projection[3] = m[3];

    m = (__m128 *)Math::Matrix4x4f::GetIdentity();
    objectMatrix[0] = m[0];
    objectMatrix[1] = m[1];
    objectMatrix[2] = m[2];
    objectMatrix[3] = m[3];

    m = (__m128 *)Math::Matrix4x4f::GetIdentity();
    partMatrix[0] = m[0];
    partMatrix[1] = m[1];
    partMatrix[2] = m[2];
    partMatrix[3] = m[3];

    float *values = ambientColor;
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;

    if ((Stub::Vector4One::s_guard & 1) == 0)
    {
        Stub::Vector4One::s_guard |= 1;
        Stub::Vector4One::s_vector.x = 1.0f;
        Stub::Vector4One::s_vector.y = 1.0f;
        Stub::Vector4One::s_vector.z = 1.0f;
        Stub::Vector4One::s_vector.w = 1.0f;
        atexit(Stub::NoOp);
    }
    {
        int *s = (int *)&Stub::Vector4One::s_vector;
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

    m = (__m128 *)Math::Matrix4x4f::GetIdentity();
    viewMatrix[0] = m[0];
    viewMatrix[1] = m[1];
    viewMatrix[2] = m[2];
    viewMatrix[3] = m[3];

    cameraPos.Math::Vector4f::Vector4f(0.0f, 0.0f, 0.0f, 1.0f);
    cameraPositionValid = false;
}
