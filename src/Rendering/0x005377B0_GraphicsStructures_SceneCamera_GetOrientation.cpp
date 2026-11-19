// Candidate for 0x005377B0 GraphicsStructures::SceneCamera::GetOrientation.

namespace GraphicsStructures {
class ICameraInner {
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
    virtual void Slot13();
    virtual void Slot14();
    virtual void* GetOrientation(void* out);
};

class SceneCamera {
public:
    void* GetOrientation(void* out);
private:
    int unk0;
public:
    ICameraInner* innerCamera;
};
}

// FUNCTION: 0x005377B0
void* GraphicsStructures::SceneCamera::GetOrientation(void* out)
{
    return this->innerCamera->GetOrientation(out);
}
