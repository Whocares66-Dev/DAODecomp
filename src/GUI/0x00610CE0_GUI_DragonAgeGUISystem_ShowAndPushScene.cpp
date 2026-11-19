namespace std {
template<class T> class vector {
public:
    bool VectorContains(T* value);
    void push_back(const T& value);
    T* first; T* last; T* end; T* reserved;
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
    int pad0[0x73];
    int lastRingFullScreen;
    std::vector<unsigned int> fullScreenRing;
    std::vector<unsigned int> fullScreens;
    void ShowAndPushScene(unsigned int sceneId);
};
}

// FUNCTION: 0x00610CE0
void GUI::DragonAgeGUISystem::ShowAndPushScene(unsigned int sceneId)
{
    if (fullScreenRing.VectorContains(&sceneId))
        lastRingFullScreen = sceneId;
    ShowScene(sceneId);
    fullScreens.push_back(sceneId);
}
