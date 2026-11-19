namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x138];
    float unk138;
    float GetFloat138();
};
}
// FUNCTION: 0x004656A0
float Renderer::ICameraInternal::GetFloat138()
{
    return unk138;
}
