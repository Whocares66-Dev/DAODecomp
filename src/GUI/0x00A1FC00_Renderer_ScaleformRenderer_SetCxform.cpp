// Candidate for 0x00A1FC00 Renderer::ScaleformRenderer::SetCxform. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <string.h>

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x20C / 4];
    float cxform[8];

    void SetCxform(const float* cxform8);
};

}

// FUNCTION: 0x00A1FC00
void Renderer::ScaleformRenderer::SetCxform(const float* cxform8)
{
    memcpy(cxform, cxform8, 32);
}
