namespace Renderer {
class PerspectiveCamera {
public:
    char pad0[0x144];
    float unk144;
    float GetAspectRatio();
};
}
// FUNCTION: 0x00A25A00
float Renderer::PerspectiveCamera::GetAspectRatio()
{
    return unk144;
}
