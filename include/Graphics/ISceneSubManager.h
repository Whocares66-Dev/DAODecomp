#pragma once

namespace Graphics {
class ISceneInstance;
class ISceneSubManager {
public:
    ISceneSubManager(int type, void* scene);
    static ISceneSubManager* Create(int kind, void* scene);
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

