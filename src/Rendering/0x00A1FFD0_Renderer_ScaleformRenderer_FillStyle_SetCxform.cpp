#include <string.h>

namespace Renderer {
class ScaleformRenderer {
public:
    class FillStyle {
    public:
        int unk0;
        int unk4;
        int unk8;
        float cx[8];
        unsigned char flag;
        void SetCxform(void* cxform);
    };
};
}

// FUNCTION: 0x00A1FFD0
void Renderer::ScaleformRenderer::FillStyle::SetCxform(void* cxform)
{
    memcpy(cx, cxform, 32);
    if (!(cx[1] > 1.0f) && !(cx[3] > 1.0f) && !(cx[5] > 1.0f) && !(cx[7] > 1.0f)) {
        flag = 0;
        return;
    }
    flag = 1;
}
