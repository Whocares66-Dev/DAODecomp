namespace GraphicsStructures {
class InnerCamera {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Slot10();
    virtual void* Slot11();
    virtual void* GetUp(void* out);
};

class SceneCamera {
public:
    void* GetUp(void* out);
private:
    int pad0;
public:
    InnerCamera* innerCamera;
};
}

// FUNCTION: 0x00537830
void* GraphicsStructures::SceneCamera::GetUp(void* out)
{
    return this->innerCamera->GetUp(out);
}
