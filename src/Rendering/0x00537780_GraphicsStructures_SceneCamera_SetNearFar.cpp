namespace Graphics {
class ICamera {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetFieldOfView(float fov);
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetNearFar(float nearPlane, float farPlane);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetNearFar(float nearPlane, float farPlane);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537780
void GraphicsStructures::SceneCamera::SetNearFar(float nearPlane, float farPlane)
{
    this->SceneCamera_data.innerCamera->SetNearFar(nearPlane, farPlane);
}
