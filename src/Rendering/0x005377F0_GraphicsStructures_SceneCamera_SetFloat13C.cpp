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
    virtual void Slot8(float value);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetFloat13C(float value);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x005377F0
void GraphicsStructures::SceneCamera::SetFloat13C(float value)
{
    this->SceneCamera_data.innerCamera->Slot8(value);
}
