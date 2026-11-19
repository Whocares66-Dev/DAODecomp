// Candidate for 0x00A1FBA0 Renderer::ScaleformRenderer::GetRenderCaps.

namespace Renderer {

class ScaleformRenderer {
public:
    virtual ~ScaleformRenderer();
    virtual bool GetRenderCaps(void* caps);
};

}

// FUNCTION: 0x00A1FBA0
bool Renderer::ScaleformRenderer::GetRenderCaps(void* caps)
{
    int* c = (int*)caps;
    c[2] = 0x36b;
    c[1] = 0x1b;
    c[0] = 0x13304;
    c[3] = 0x1000;
    return true;
}
