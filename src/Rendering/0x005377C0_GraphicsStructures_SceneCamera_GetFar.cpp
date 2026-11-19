namespace GraphicsStructures {
class InnerCamera {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual float GetFar();
};

class SceneCamera {
public:
    float GetFar();
public:
    struct Data {
        void* sceneCamera;
        InnerCamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x005377C0
float GraphicsStructures::SceneCamera::GetFar()
{
    return this->SceneCamera_data.innerCamera->GetFar();
}
