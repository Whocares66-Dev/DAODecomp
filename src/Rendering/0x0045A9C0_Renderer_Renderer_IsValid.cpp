namespace Renderer {
class Renderer {
public:
    char pad0[0x40];
    bool f;
    bool IsValid();
};
}
// FUNCTION: 0x0045A9C0
bool Renderer::Renderer::IsValid()
{
    return f;
}
