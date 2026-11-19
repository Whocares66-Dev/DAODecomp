namespace Graphics {
class ISceneInstance;
class ISceneSubManager {
public:
    virtual ~ISceneSubManager() throw();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind);
    struct Data {
        int kind;
        ISceneInstance* scene;
    };
    Data ISceneSubManager_data;
};
}

// FUNCTION: 0x00810D30
void Graphics::ISceneSubManager::OnObjectEvent(void* object, int kind)
{
    switch (kind) {
    case 1:
        OnObjectRemoved(object);
        break;
    case 2:
        OnObjectAdded(object);
        break;
    }
}
