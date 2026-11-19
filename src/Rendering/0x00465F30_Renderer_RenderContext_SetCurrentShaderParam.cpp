// Candidate for 0x00465F30 Renderer::RenderContext::SetCurrentShaderParam. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class RenderContext {
public:
    int pad0[81];              // 0x000..0x143
    void* currentShaderParam;  // +0x144
    void SetCurrentShaderParam(void* param);
};
}

// FUNCTION: 0x00465F30
void Renderer::RenderContext::SetCurrentShaderParam(void* param)
{
    this->currentShaderParam = param;
}
