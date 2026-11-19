// Candidate for 0x005379E0 GraphicsStructures::SceneCamera::SetScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance;
}

namespace Stub {
void* __fastcall GetDword_0xC0(Graphics::ISceneInstance* s);
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void SetScene(Graphics::ISceneInstance* scene);
private:
    int pad0[0x24 / 4];
public:
    struct Data {
        void* sceneCamera;
        void* scene;
    } SceneCamera_data;
};
}

// FUNCTION: 0x005379E0
void GraphicsStructures::SceneCamera::SetScene(Graphics::ISceneInstance* scene)
{
    this->SceneCamera_data.scene = scene;
    this->SceneCamera_data.sceneCamera = Stub::GetDword_0xC0(scene);
}
