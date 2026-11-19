namespace Renderer {
class EclipseUmbraScene {
public:
    void SetCutoff(float value, bool force);
};
}

namespace Graphics {
class ISceneCamera {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void SetCutoffValue(float value);
};

class ISceneInstance {
public:
    int pad0[0x30];
    ISceneCamera* camera;
    int pad1[4];
    Renderer::EclipseUmbraScene* umbraScene;
    void SetCutoff(float value, bool flag);
};
}

// FUNCTION: 0x00538060
void Graphics::ISceneInstance::SetCutoff(float value, bool flag)
{
    if (umbraScene != 0) {
        umbraScene->SetCutoff(value, flag);
    }
    if (camera != 0) {
        camera->SetCutoffValue(value);
    }
}
