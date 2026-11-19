namespace Renderer {
class RenderContext {
public:
    char pad0[0x144];
    int unk144;
    int GetCurrentShaderParam();
};
}
// FUNCTION: 0x00465F40
int Renderer::RenderContext::GetCurrentShaderParam()
{
    return unk144;
}
