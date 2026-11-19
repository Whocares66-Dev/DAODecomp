#include <xmmintrin.h>

namespace Renderer {
class RenderContext {
public:
    int pad0[60];              // 0x000..0x0EF
    __m128 viewMatrix[4];      // +0xF0 (float[16])
    int pad1[4];               // 0x130..0x13F
    bool unk140;               // +0x140
    void SetViewMatrix(void* matrix);
};
}

// FUNCTION: 0x004660D0
void Renderer::RenderContext::SetViewMatrix(void* matrix)
{
    this->unk140 = false;
    __m128* src = (__m128*)matrix;
    this->viewMatrix[0] = src[0];
    this->viewMatrix[1] = src[1];
    this->viewMatrix[2] = src[2];
    this->viewMatrix[3] = src[3];
}
