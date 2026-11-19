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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void* GetRight(void* out);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void* GetRight(void* out);
private:
    int pad0;
public:
    struct Data {
        Graphics::ICamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537840
void* GraphicsStructures::SceneCamera::GetRight(void* out)
{
    return this->SceneCamera_data.innerCamera->GetRight(out);
}
