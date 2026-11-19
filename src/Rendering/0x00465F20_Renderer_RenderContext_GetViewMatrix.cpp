namespace Renderer {
class RenderContext {
public:
    char pad0[0xf0];
    int unkF0;
    int* GetViewMatrix();
};
}
// FUNCTION: 0x00465F20
int* Renderer::RenderContext::GetViewMatrix()
{
    return &unkF0;
}
