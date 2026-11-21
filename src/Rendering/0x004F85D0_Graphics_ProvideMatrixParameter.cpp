#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) class Matrix4x4f {
public:
    struct Row {
        float x, y, z, w;
    };
    Row row0, row1, row2, row3;
    Matrix4x4f& operator=(const Matrix4x4f& src);
    Matrix4x4f* Transpose(Matrix4x4f* out);
    Matrix4x4f* InverseRigid(Matrix4x4f* out);
    static Matrix4x4f* Multiply(Matrix4x4f* out, void* a, void* b);
    static void* GetIdentity();
};
}

namespace Renderer {
class RenderContext {
public:
    void* GetViewMatrix();
    void* GetCurrentShaderParam();
};
}

class ShaderParam {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08(void* m, int size, int arg);
};

class Graphics {
public:
    static bool __cdecl ProvideMatrixParameter(int usageId, void* renderContext, void* parameter, int arg4);
};

// FUNCTION: 0x004F85D0
bool __cdecl Graphics::ProvideMatrixParameter(int usageId, void* renderContext, void* parameter, int arg4)
{
    bool bl = false;
    Math::Matrix4x4f local350;
    Math::Matrix4x4f local290;
    Math::Matrix4x4f temps[9];
    Math::Matrix4x4f local2d0;
    Math::Matrix4x4f local310;

    switch (usageId) {
    case 0x22:
        bl = true;
    case 0x21:
        local350 = *(Math::Matrix4x4f*)renderContext;
        break;
    case 0x24:
        bl = true;
    case 0x23:
        local350 = *(Math::Matrix4x4f*)((Renderer::RenderContext*)renderContext)->GetViewMatrix();
        break;
    case 0x26:
        bl = true;
    case 0x25:
        local350 = *(Math::Matrix4x4f*)((Renderer::RenderContext*)renderContext)->GetViewMatrix();
        local350 = *local350.InverseRigid(&temps[3]);
        break;
    case 2:
        bl = true;
    case 1:
        local350 = *(Math::Matrix4x4f*)((char*)renderContext + 0x40);
        break;
    case 4:
        bl = true;
    case 3:
        local350 = *(Math::Matrix4x4f*)((char*)renderContext + 0x80);
        break;
    case 6:
        bl = true;
    case 5:
        local350 = *((Math::Matrix4x4f*)((char*)renderContext + 0x80))->InverseRigid(&temps[8]);
        break;
    case 8:
        bl = true;
    case 7:
        local350 = *Math::Matrix4x4f::Multiply(&temps[0], Math::Matrix4x4f::Multiply(&temps[5], renderContext, ((Renderer::RenderContext*)renderContext)->GetViewMatrix()), (char*)renderContext + 0x80);
        break;
    case 10:
        bl = true;
    case 9:
        local350 = *Math::Matrix4x4f::Multiply(&temps[7], ((Renderer::RenderContext*)renderContext)->GetViewMatrix(), (char*)renderContext + 0x80);
        break;
    case 12:
        bl = true;
    case 11:
        local350 = *Math::Matrix4x4f::Multiply(&temps[2], ((Renderer::RenderContext*)renderContext)->GetViewMatrix(), (char*)renderContext + 0x80)->InverseRigid(&temps[1]);
        break;
    case 0x27:
        local350 = *Math::Matrix4x4f::Multiply(&temps[4], renderContext, ((Renderer::RenderContext*)renderContext)->GetViewMatrix());
        break;
    case 14:
        bl = true;
    case 13:
        local2d0 = *Math::Matrix4x4f::Multiply(&temps[6], ((Renderer::RenderContext*)renderContext)->GetViewMatrix(), (char*)renderContext + 0x80);
        local310 = *(Math::Matrix4x4f*)Math::Matrix4x4f::GetIdentity();
        local310.row0.w = local2d0.row0.w;
        local310.row1.w = local2d0.row1.w;
        local310.row2.w = local2d0.row2.w;
        local350 = *Math::Matrix4x4f::Multiply(&local290, renderContext, &local310);
        break;
    case 0x13:
        local350 = *(Math::Matrix4x4f*)((Renderer::RenderContext*)renderContext)->GetCurrentShaderParam();
        break;
    default:
        return false;
    }
    if (bl) {
        Math::Matrix4x4f* t = local350.Transpose(&local290);
        *(__m128*)&local350.row0 = *(__m128*)&t->row0;
        *(__m128*)&local350.row1 = *(__m128*)&t->row1;
        *(__m128*)&local350.row2 = *(__m128*)&t->row2;
        *(__m128*)&local350.row3 = *(__m128*)&t->row3;
    }
    ((ShaderParam*)parameter)->vf08(&local350, 0x40, arg4);
    return true;
}
