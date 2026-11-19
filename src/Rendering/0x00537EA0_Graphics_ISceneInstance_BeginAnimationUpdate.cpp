namespace Graphics {
class ISceneInstance;

class IAnimationManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void BeginUpdate(ISceneInstance* scene, void* frame);
};

class ISceneInstance {
public:
    int pad0[0x36];
    IAnimationManager* animManager;
    void BeginAnimationUpdate(void* frame);
};
}

// FUNCTION: 0x00537EA0
void Graphics::ISceneInstance::BeginAnimationUpdate(void* frame)
{
    animManager->BeginUpdate(this, frame);
}
