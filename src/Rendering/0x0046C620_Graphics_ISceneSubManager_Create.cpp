namespace Graphics {
class ISceneInstance;
class ISceneSubManager {
public:
    static ISceneSubManager* Create(int kind, void* scene);
    virtual ~ISceneSubManager() throw();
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

namespace Animation {
class AnimSceneManagerDefault {
public:
    AnimSceneManagerDefault(void* param_1);
    char pad0[0x40];
};
}

namespace Renderer {
class LightManagerDefault {
public:
    LightManagerDefault(void* scene);
    char pad0[0x130];
};
class EmitterManager {
public:
    EmitterManager(void* owner);
    char pad0[0x64];
};
}

// FUNCTION: 0x0046C620
Graphics::ISceneSubManager* Graphics::ISceneSubManager::Create(int kind, void* scene)
{
    switch (kind) {
    case 0:
        return (ISceneSubManager*)new Animation::AnimSceneManagerDefault(scene);
    case 1:
        return (ISceneSubManager*)new Renderer::LightManagerDefault(scene);
    case 2:
        return (ISceneSubManager*)new Renderer::EmitterManager(scene);
    }
    return 0;
}
