namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x13c];
    float unk13C;
    float GetFloat13C();
};
}
// FUNCTION: 0x004656B0
float Renderer::ICameraInternal::GetFloat13C()
{
    return unk13C;
}
