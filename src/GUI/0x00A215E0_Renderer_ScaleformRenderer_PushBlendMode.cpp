class GArrayDataBase {
public:
    int* data;
    unsigned int size;
    void Resize(unsigned int newSize);
    __forceinline void PushBack(const int& v) {
        unsigned int n = size + 1;
        Resize(n);
        data[n - 1] = v;
    }
};

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x2F8 / 4];
    int cur;
    GArrayDataBase stack;

    void ApplyBlendMode(int blendMode);
    void PushBlendMode(int blendMode);
};

}

// FUNCTION: 0x00A215E0
void Renderer::ScaleformRenderer::PushBlendMode(int blendMode)
{
    stack.PushBack(cur);
    if (blendMode > 2 && cur != blendMode) {
        cur = blendMode;
        ApplyBlendMode(blendMode);
    }
}
