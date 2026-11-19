// Candidate for 0x005396B0 Graphics::ISceneInstance::PrepareFrame.

namespace Renderer {
void CacheFrameParameters();
class EclipseUmbraScene {
public:
    void UpdateEmitters();
};
}

namespace Graphics {
class ISceneInstanceManager {
public:
    virtual void vfunc0();
    virtual void Update();
};

class ISceneInstance {
public:
    int pad0[0x35];
    Renderer::EclipseUmbraScene* umbraScene;
    ISceneInstanceManager* animManager;
    ISceneInstanceManager* lightManager;
    ISceneInstanceManager* emitterManager;
    void UpdateWind();
    void UpdateSky();
    void CopyLayoutVector4ToGlobal();
    void PrepareFrame();
};
}

// FUNCTION: 0x005396B0
void Graphics::ISceneInstance::PrepareFrame()
{
    Renderer::CacheFrameParameters();
    animManager->Update();
    lightManager->Update();
    emitterManager->Update();
    if (umbraScene != 0) {
        umbraScene->UpdateEmitters();
    }
    UpdateWind();
    UpdateSky();
    CopyLayoutVector4ToGlobal();
}
