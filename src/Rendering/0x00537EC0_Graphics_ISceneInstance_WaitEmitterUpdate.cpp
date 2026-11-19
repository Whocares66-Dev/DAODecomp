namespace Graphics {
class EmitterManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WaitUpdate();
};

class ISceneInstance {
public:
    int pad0[0x38];
    void* emitterManager;
    void WaitEmitterUpdate();
};
}

// FUNCTION: 0x00537EC0
void Graphics::ISceneInstance::WaitEmitterUpdate()
{
    if (emitterManager != 0) {
        reinterpret_cast<EmitterManager*>(emitterManager)->WaitUpdate();
    }
}
