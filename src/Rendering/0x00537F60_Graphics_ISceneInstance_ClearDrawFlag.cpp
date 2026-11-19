namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x11];
    bool unk11;
    void ClearDrawFlag();
};
}
// FUNCTION: 0x00537F60
void Graphics::ISceneInstance::ClearDrawFlag()
{
    unk11 = false;
}
