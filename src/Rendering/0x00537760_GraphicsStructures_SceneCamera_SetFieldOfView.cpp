namespace Graphics {
class ICamera {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetFieldOfView(float fov);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetFieldOfView(float fov);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537760
void GraphicsStructures::SceneCamera::SetFieldOfView(float fov)
{
    this->SceneCamera_data.innerCamera->SetFieldOfView(fov);
}
