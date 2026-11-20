namespace Renderer {
class EclipseUmbraScene {
public:
    void RemoveObject(void* objectInterface);
};
}

class Core { public: int pad[4]; template<class T> void VectorRemoveValue(T value); };
namespace Graphics {
class ISceneSubManager {
public:
    virtual ~ISceneSubManager() throw();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void*, void*);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void*);
    virtual void vf18();
    virtual void OnObjectRemoved(void*);
};
}

namespace Graphics {
class ISceneInstance {
public:
    char pad0[0xD0];
    unsigned char simple;
    unsigned char pad1[3];
    Renderer::EclipseUmbraScene* umbraScene;
    ISceneSubManager* animManager;
    ISceneSubManager* lightManager;
    ISceneSubManager* emitterManager;
    Core pendingObjects;
    void OnObjectRemoved(void* objectInterface);
};
}

// FUNCTION: 0x00539710
void Graphics::ISceneInstance::OnObjectRemoved(void* objectInterface)
{
    if (simple == 0) {
        void* pvVar1 = objectInterface;
        umbraScene->RemoveObject(pvVar1);
        animManager->OnObjectRemoved(pvVar1);
        lightManager->OnObjectRemoved(pvVar1);
        emitterManager->OnObjectRemoved(pvVar1);
        return;
    }
    void* object = objectInterface ? (char*)objectInterface - 8 : 0;
    objectInterface = object ? (char*)object + 4 : 0;
    pendingObjects.VectorRemoveValue<void*>(&objectInterface);
}
