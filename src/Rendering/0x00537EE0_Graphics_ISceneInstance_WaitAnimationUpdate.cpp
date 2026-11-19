// Candidate for 0x00537EE0 Graphics::ISceneInstance::WaitAnimationUpdate.

namespace Graphics {

class ISceneAnimManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WaitUpdate();
};

class ISceneInstance {
public:
    int pad0[0x36];
    ISceneAnimManager* animManager;
    void WaitAnimationUpdate();
};

}

// FUNCTION: 0x00537EE0
void Graphics::ISceneInstance::WaitAnimationUpdate()
{
    if (animManager != 0) {
        animManager->WaitUpdate();
    }
}
