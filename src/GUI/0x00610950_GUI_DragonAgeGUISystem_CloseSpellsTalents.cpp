// Candidate for 0x00610950 GUI::DragonAgeGUISystem::CloseSpellsTalents.

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();                 // slot 0
    virtual void* Clone();                        // slot 1
    virtual void RegisterClass();                 // slot 2
    virtual void RegisterMessageHandlers();       // slot 3
    virtual ~DragonAgeGUISystem();                // slot 4
    virtual bool Initialize(void* arg);           // slot 5
    virtual void vf18();                          // slot 6
    virtual void Shutdown();                      // slot 7
    virtual void Update();                        // slot 8
    virtual void CacheInGameScenes();             // slot 9
    virtual void Unload();                        // slot 10
    virtual void SetGuiVisible(bool visible);     // slot 11
    virtual void SceneIdByName(void* name);       // slot 12
    virtual void ShowScene(int sceneId);          // slot 13
    virtual void CloseScene(int sceneId);         // slot 14
    void CloseSpellsTalents();
};
}

// FUNCTION: 0x00610950
void GUI::DragonAgeGUISystem::CloseSpellsTalents()
{
    CloseScene(10);
}
