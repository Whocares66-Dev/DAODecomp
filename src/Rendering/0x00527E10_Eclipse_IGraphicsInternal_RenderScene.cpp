#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class Renderer {
public:
    void BeginRender(void* camera);
    void Clear();
    void EndRender(void* camera);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527E10
void Eclipse::IGraphicsInternal::RenderScene(Graphics::ISceneInstance* scene)
{
    static Graphics::ISceneInstance* volatile s_lastRenderedScene;
    Graphics::ISceneInstance* old = scene58;
    scene58 = scene;
    s_lastRenderedScene = scene;
    void* camera = scene->GetCamera();
    Renderer::Renderer* r = (Renderer::Renderer*)scene->offscreenTarget;

    if (camera != 0) {
        if (r != 0) {
            r->BeginRender(camera);
            r->Clear();
        }
        scene->DrawScene();
        scene->FinishDraw();
        if (r != 0)
            r->EndRender(camera);
    }
    scene->ClearDrawFlag();
    scene58 = old;
}
