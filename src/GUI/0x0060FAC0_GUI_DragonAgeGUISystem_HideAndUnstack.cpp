namespace Core {
template <class T>
class VectorStandIn {
public:
    void VectorRemoveValue(T* value);
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void* arg);
    virtual void vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible();
    virtual void SceneIdByName();
    virtual void ShowScene(unsigned int sceneId);
    virtual void CloseScene(int sceneId);
    int pad0[(0x1E4 - 4) / 4];
    Core::VectorStandIn<int> fullScreens;
    void HideAndUnstack(int sceneId);
};
}

// FUNCTION: 0x0060FAC0
void GUI::DragonAgeGUISystem::HideAndUnstack(int sceneId)
{
    CloseScene(sceneId);
    fullScreens.VectorRemoveValue(&sceneId);
}
