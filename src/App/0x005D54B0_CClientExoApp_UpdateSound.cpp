// Candidate for 0x005D54B0 CClientExoApp::UpdateSound.

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
};

class CCArea {
public:
    void UpdateTriggersAtListener(Vec3f* position);
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class SoundManager {
public:
    static void* Get();
    void Update(int mode, float dt);
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x110];
    GameModeController* gameModeController;

    CCModule* GetModule();
    void UpdateSound(float dt);
};

// FUNCTION: 0x005D54B0
void CClientExoApp::UpdateSound(float dt)
{
    CCModule* module = GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            SoundManager* sm = (SoundManager*)SoundManager::Get();
            char* listener = *(char**)((char*)sm + 0x90);
            Vec3f pos;
            if (listener != 0) {
                pos.x = *(float*)(listener + 0x10);
                pos.y = *(float*)(listener + 0x14);
                pos.z = *(float*)(listener + 0x18);
            } else {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
            }
            area->UpdateTriggersAtListener(&pos);
        }
    }
    GameModeController* gmc = gameModeController;
    ((SoundManager*)SoundManager::Get())->Update(gmc->GetGameMode(), dt);
}
