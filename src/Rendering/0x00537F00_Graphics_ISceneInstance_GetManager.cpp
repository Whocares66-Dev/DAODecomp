namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x36];
    void* animManager;
    void* lightManager;
    void* emitterManager;
    void* GetManager(int kind);
};
}

// FUNCTION: 0x00537F00
void* Graphics::ISceneInstance::GetManager(int kind)
{
    switch (kind) {
    case 0:
        return animManager;
    case 1:
        return lightManager;
    case 2:
        return emitterManager;
    }
    return 0;
}
