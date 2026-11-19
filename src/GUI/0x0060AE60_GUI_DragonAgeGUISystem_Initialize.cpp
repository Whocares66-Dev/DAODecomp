namespace GuiCommands {
void __cdecl RegisterDragonAgeCommands(void* commandTable);
}

struct ScaleformManager {
    int pad0[0x2a];
    int commands;
};

namespace GUI {
class GUISystem {
public:
    bool Initialize(void* arg);
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    int pad0[0x7a];
    int field1E8;
};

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
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene(int sceneId);
    int pad0[0x47];
    ScaleformManager* scaleformManager;
};
}

// FUNCTION: 0x0060AE60
bool GUI::DragonAgeGUISystem::Initialize(void* arg)
{
    bool bVar1 = ((GUI::GUISystem*)this)->Initialize(arg);
    GuiCommands::RegisterDragonAgeCommands(&this->scaleformManager->commands);
    EclipseGame* game = EclipseGame::Get();
    if (game->field1E8 != 0)
        this->CacheScene(0x12);
    return bVar1;
}
