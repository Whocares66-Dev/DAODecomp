namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    T* Back();
    int Size() const { return first == 0 ? 0 : ((char*)last - (char*)first) >> 2; }
    void PopBack() {
        if (Size() != 0) {
            last = last - 1;
        }
    }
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
    virtual bool CloseScene(int sceneId);
    char pad0[0x1e0];
    ECBase::ECDynArray<unsigned int> fullScreenIds;

    void PopFullScreen();
};
}

// FUNCTION: 0x0060F1E0
void GUI::DragonAgeGUISystem::PopFullScreen()
{
    if (fullScreenIds.Size() != 0) {
        void** vt = *(void***)this;
        ((void (__thiscall *)(void*, unsigned int))vt[14])(this, *fullScreenIds.Back());
        fullScreenIds.PopBack();
    }
}
