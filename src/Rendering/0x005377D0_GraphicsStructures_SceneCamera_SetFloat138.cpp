// Candidate for 0x005377D0 GraphicsStructures::SceneCamera::SetFloat138.

namespace Graphics {
class ICamera {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetFloat138(float value);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetFloat138(float value);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x005377D0
void GraphicsStructures::SceneCamera::SetFloat138(float value)
{
    this->SceneCamera_data.innerCamera->SetFloat138(value);
}
