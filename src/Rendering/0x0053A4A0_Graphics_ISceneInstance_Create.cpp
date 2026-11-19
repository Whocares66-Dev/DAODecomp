namespace Graphics {
class ISceneInstance {
public:
    ISceneInstance(bool deferring);
    int pad0[0x23];
    unsigned char unk8C;
    int pad1[0x11];
    void* umbraScene;
    int pad2[10];
    static ISceneInstance* Create(bool deferring);
};
}

// FUNCTION: 0x0053A4A0
Graphics::ISceneInstance* __cdecl Graphics::ISceneInstance::Create(bool deferring)
{
    return new ISceneInstance(deferring);
}
