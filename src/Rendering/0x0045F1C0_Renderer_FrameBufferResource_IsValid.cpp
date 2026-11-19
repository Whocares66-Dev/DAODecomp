namespace Renderer {
class FrameBufferResource {
public:
    char pad0[0x28];
    bool unk28;
    bool IsValid();
};
}
// FUNCTION: 0x0045F1C0
bool Renderer::FrameBufferResource::IsValid()
{
    return unk28;
}
