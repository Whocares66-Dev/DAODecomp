// The original translation unit of the object 0x00465F20..0x00466820 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/RenderContext.h"
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"

namespace Stub
{
void __cdecl NoOp();

namespace Vector4One
{
// The guarded (1, 1, 1, 1) the render context and the splat parameters copy (0x00C1E884, guard 0x00C1E894).
Math::Float4 s_vector;

int s_guard;

} // namespace Vector4One

} // namespace Stub

extern Renderer::RenderContext g_viewState;

#include "Math/Vector3f.h"

extern const float DAT_00AF0DF8[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);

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

// From src/Core/0x004662D0_Math_Matrix4x4f_Inverse.cpp
// FUNCTION: 0x004662D0
void Math::Matrix4x4f::Inverse(float *out, float *in)
{

    float fVar2;

    float fVar4;

    float fVar6;

    float fVar8;

    float fVar10;

    float fVar12;

    float fVar14;

    float fVar16;

    float fVar18;

    float fVar20;

    float fVar22;

    float fVar24;

    float fVar26;

    float fVar28;

    float fVar30;

    float fVar1_0 = in[12];

    float fVar2_0 = in[13];

    float fVar3_0 = in[14];

    float fVar4_0 = in[15];

    float fVar5_0 = *in;

    float fVar6_0 = in[1];

    float fVar7_0 = in[2];

    float fVar8_0 = in[3];

    float fVar9_0 = in[4];

    float fVar10_0 = in[5];

    float fVar11_0 = in[6];

    float fVar12_0 = in[7];

    float fVar13_0 = in[8];

    float fVar14_0 = in[9];

    float fVar15_0 = in[10];

    float fVar16_0 = in[11];

    float fVar22_0 = fVar2_0 * fVar13_0 - fVar1_0 * fVar14_0;

    float fVar18_0 = fVar3_0 * fVar13_0 - fVar15_0 * fVar1_0;

    float fVar17_0 = fVar4_0 * fVar13_0 - fVar16_0 * fVar1_0;

    float fVar21_0 = fVar14_0 * fVar3_0 - fVar15_0 * fVar2_0;

    float fVar20_0 = fVar4_0 * fVar14_0 - fVar16_0 * fVar2_0;

    float fVar19_0 = fVar15_0 * fVar4_0 - fVar3_0 * fVar16_0;

    *out = (fVar10_0 * fVar19_0 - fVar11_0 * fVar20_0) + fVar12_0 * fVar21_0;

    out[4] = -(fVar18_0 * fVar12_0 + (fVar19_0 * fVar9_0 - fVar17_0 * fVar11_0));

    out[8] = (fVar20_0 * fVar9_0 - fVar17_0 * fVar10_0) + fVar22_0 * fVar12_0;

    out[12] = -((fVar21_0 * fVar9_0 - fVar18_0 * fVar10_0) + fVar22_0 * fVar11_0);

    float fVar24_0 = -((fVar6_0 * fVar19_0 - fVar7_0 * fVar20_0) + fVar8_0 * fVar21_0);

    out[1] = fVar24_0;

    float fVar29_0 = fVar18_0 * fVar8_0 + (fVar5_0 * fVar19_0 - fVar17_0 * fVar7_0);

    out[5] = fVar29_0;

    float fVar28_0 = -(fVar22_0 * fVar8_0 + (fVar20_0 * fVar5_0 - fVar17_0 * fVar6_0));

    out[9] = fVar28_0;

    float fVar21_1 = fVar22_0 * fVar7_0 + (fVar21_0 * fVar5_0 - fVar18_0 * fVar6_0);

    out[13] = fVar21_1;

    float fVar19_1 = fVar9_0 * fVar4_0 - fVar12_0 * fVar1_0;

    float fVar18_1 = fVar9_0 * fVar2_0 - fVar10_0 * fVar1_0;

    float fVar30_0 = fVar9_0 * fVar3_0 - fVar11_0 * fVar1_0;

    float fVar17_1 = fVar10_0 * fVar3_0 - fVar11_0 * fVar2_0;

    float fVar1_1 = fVar10_0 * fVar4_0 - fVar12_0 * fVar2_0;

    float fVar2_1 = fVar11_0 * fVar4_0 - fVar12_0 * fVar3_0;

    float fVar22_1 = fVar17_1 * fVar8_0 + (fVar2_1 * fVar6_0 - fVar1_1 * fVar7_0);

    out[2] = fVar22_1;

    float fVar20_1 = -(fVar30_0 * fVar8_0 + (fVar2_1 * fVar5_0 - fVar19_1 * fVar7_0));

    out[6] = fVar20_1;

    float fVar19_2 = fVar18_1 * fVar8_0 + (fVar1_1 * fVar5_0 - fVar19_1 * fVar6_0);

    out[10] = fVar19_2;

    float fVar17_2 = -(fVar18_1 * fVar7_0 + (fVar17_1 * fVar5_0 - fVar30_0 * fVar6_0));

    out[14] = fVar17_2;

    float fVar4_1 = fVar14_0 * fVar9_0 - fVar13_0 * fVar10_0;

    float fVar18_2 = fVar15_0 * fVar9_0 - fVar13_0 * fVar11_0;

    float fVar13_1 = fVar16_0 * fVar9_0 - fVar13_0 * fVar12_0;

    float fVar3_1 = fVar15_0 * fVar10_0 - fVar14_0 * fVar11_0;

    float fVar1_2 = fVar16_0 * fVar10_0 - fVar14_0 * fVar12_0;

    float fVar2_2 = fVar11_0 * fVar16_0 - fVar15_0 * fVar12_0;

    float fVar10_1 = -(fVar3_1 * fVar8_0 + (fVar2_2 * fVar6_0 - fVar1_2 * fVar7_0));

    out[3] = fVar10_1;

    float fVar9_1 = fVar18_2 * fVar8_0 + (fVar2_2 * fVar5_0 - fVar13_1 * fVar7_0);

    out[7] = fVar9_1;

    float fVar2_3 = -(fVar4_1 * fVar8_0 + (fVar1_2 * fVar5_0 - fVar6_0 * fVar13_1));

    out[11] = fVar2_3;

    float fVar3_2 = (fVar3_1 * fVar5_0 - fVar18_2 * fVar6_0) + fVar7_0 * fVar4_1;

    out[15] = fVar3_2;

    float fVar1_3 = (out[4]) * fVar6_0 + (*out) * fVar5_0 + (out[8]) * fVar7_0 + (out[12]) * fVar8_0;

    if (!(fVar1_3 == 1.0f))
    {

        fVar1_3 = 1.0 / fVar1_3;

        *out = fVar1_3 * (*out);

        out[1] = fVar1_3 * fVar24_0;

        out[2] = fVar1_3 * fVar22_1;

        out[3] = fVar1_3 * fVar10_1;

        out[4] = fVar1_3 * (out[4]);

        out[5] = fVar1_3 * fVar29_0;

        out[6] = fVar1_3 * fVar20_1;

        out[7] = fVar1_3 * fVar9_1;

        out[8] = (out[8]) * fVar1_3;

        out[9] = fVar1_3 * fVar28_0;

        out[10] = fVar1_3 * fVar19_2;

        out[11] *= fVar1_3;

        out[12] = fVar1_3 * (out[12]);

        out[13] = fVar1_3 * fVar21_1;

        out[14] = fVar1_3 * fVar17_2;

        out[15] = fVar3_2 * fVar1_3;

        return;
    }
}

namespace Endian
{
void SwapUInt32Array(void *data, unsigned int count);
}

extern const float DAT_00AF0DF8[16] = {};
