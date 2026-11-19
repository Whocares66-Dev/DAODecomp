namespace Graphics {
class ICamera {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void SetViewport(int x, int y, int width, int height);
};
class IViewportTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void SetViewport(int x, int y, int width, int height);
};
class ISceneInstance {
public:
    IViewportTarget* GetDword_0xC0();
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetViewport(int x, int y, int width, int height);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
        int pad1[8];
        Graphics::ISceneInstance* scene;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537710
void GraphicsStructures::SceneCamera::SetViewport(int x, int y, int width, int height)
{
    this->SceneCamera_data.innerCamera->SetViewport(x, y, width, height);
    if (this->SceneCamera_data.scene != 0) {
        Graphics::IViewportTarget* target = this->SceneCamera_data.scene->GetDword_0xC0();
        if (target != 0) {
            target->SetViewport(x, y, width, height);
        }
    }
}
