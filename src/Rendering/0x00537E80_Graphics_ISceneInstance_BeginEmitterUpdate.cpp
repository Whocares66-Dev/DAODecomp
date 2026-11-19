namespace Graphics {
class EmitterManager {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void BeginUpdate(void* scene, void* frame);
};

class ISceneInstance {
public:
    int pad0[0x38];
    EmitterManager* emitterManager;
    void BeginEmitterUpdate(void* frame);
};
}

// FUNCTION: 0x00537E80
void Graphics::ISceneInstance::BeginEmitterUpdate(void* frame)
{
    emitterManager->BeginUpdate(this, frame);
}
