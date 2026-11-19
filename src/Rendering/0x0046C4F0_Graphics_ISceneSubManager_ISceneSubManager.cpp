// Candidate for 0x0046C4F0 Graphics::ISceneSubManager::ISceneSubManager. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance;
class ISceneSubManager {
public:
    ISceneSubManager(int type, void* scene);
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind) = 0;
    struct Data {
        int kind;
        ISceneInstance* scene;
    };
    Data ISceneSubManager_data;
};
}

// FUNCTION: 0x0046C4F0
Graphics::ISceneSubManager::ISceneSubManager(int type, void* scene)
{
    ISceneSubManager_data.kind = type;
    ISceneSubManager_data.scene = (ISceneInstance*)scene;
}
