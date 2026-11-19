namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x130];
    float unk130;
    float GetNear();
};
}
// FUNCTION: 0x00465750
float Renderer::ICameraInternal::GetNear()
{
    return unk130;
}
