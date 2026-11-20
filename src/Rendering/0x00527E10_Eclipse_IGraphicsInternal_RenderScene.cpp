namespace Renderer {
class Renderer {
public:
    void BeginRender(void* camera);
    void Clear();
    void EndRender(void* camera);
};
}

namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x84];
    Renderer::Renderer* renderer;
    void DrawScene();
    void FinishDraw();
    void ClearDrawFlag();
};
}

class Stub {
public:
    void* GetDword_0xC0();
};

namespace Eclipse {
class IGraphicsInternal {
public:
    struct Data {
        char pad0[0x58];
        void* field58;
    } IGraphicsInternal_data;
    void RenderScene(void* scene);
};
}

// FUNCTION: 0x00527E10
void Eclipse::IGraphicsInternal::RenderScene(void* scene)
{
    static void* volatile s_lastRenderedScene;
    void* old = IGraphicsInternal_data.field58;
    IGraphicsInternal_data.field58 = scene;
    s_lastRenderedScene = scene;
    void* camera = ((Stub*)scene)->GetDword_0xC0();
    Renderer::Renderer* r = ((Graphics::ISceneInstance*)scene)->renderer;

    if (camera != 0) {
        if (r != 0) {
            r->BeginRender(camera);
            r->Clear();
        }
        ((Graphics::ISceneInstance*)scene)->DrawScene();
        ((Graphics::ISceneInstance*)scene)->FinishDraw();
        if (r != 0)
            r->EndRender(camera);
    }
    ((Graphics::ISceneInstance*)scene)->ClearDrawFlag();
    IGraphicsInternal_data.field58 = old;
}
