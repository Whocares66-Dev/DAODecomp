namespace Renderer {
class PerspectiveCamera {
public:
    char pad0[0x140];
    float unk140;
    float GetFieldOfView();
};
}
// FUNCTION: 0x00A259F0
float Renderer::PerspectiveCamera::GetFieldOfView()
{
    return unk140;
}
