namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x134];
    float unk134;
    float GetFar();
};
}
// FUNCTION: 0x00465760
float Renderer::ICameraInternal::GetFar()
{
    return unk134;
}
