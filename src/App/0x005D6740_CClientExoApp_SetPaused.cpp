// Candidate for 0x005D6740 CClientExoApp::SetPaused.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SoundManager {
public:
    static SoundManager* Get();
    bool SetCategoryPaused(const std::wstring& categoryName, bool paused);
    void StopByPath(const std::wstring& path);
    void PlayOneShot(const std::wstring& path, void* pos, bool loadProject, void* params);
};

class BoolAttribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(bool value);
    bool GetByte_0xC();
    int pad[3];
};

class TutorialControl {
public:
    char pad0[0x88];
    int i88;
    char pad1[0x9c - 0x8c];
    int i9c;
    void RefreshPopup();
    void SendEvent(int type, class CScriptEvent* ev);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* unk498;
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
    void OnPausedChanged(bool paused);
};

class CClientExoApp {
public:
    char pad0[0xd8];
    BoolAttribute pausedFlag;
    BoolAttribute secondPausedFlag;
    unsigned int pausedSince;
    unsigned int pausedTotal;
    char pad1[0x114 - 0x100];
    GameModeController* gameModeController;

    CCModule* GetModule();
    void SetWorldClocksStopped(bool paused);
    void SetPaused(bool paused, bool param2);
};

extern CClientExoApp* g_clientExoApp;
unsigned long GetTickCount();

// FUNCTION: 0x005D6740
void CClientExoApp::SetPaused(bool paused, bool param2)
{
    if (pausedFlag.GetByte_0xC() == paused) {
        return;
    }
    if (!paused) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            m = g_clientExoApp->GetModule();
            TutorialControl* tc = m->unk498;
            if (tc != 0 && tc->i88 != 0) {
                int ev = tc->i9c;
                if (ev != 0x42d || param2 == paused) {
                    tc->RefreshPopup();
                    return;
                }
                tc->SendEvent(0x42d, 0);
            }
        }
    }
    SetWorldClocksStopped(paused);
    gameModeController->OnPausedChanged(paused);
    if (paused) {
        GameModeController* controller = gameModeController;
        int mode = controller->currentMode;
        if (mode == 1 || mode == 0 || mode == 2 || mode == 4 || mode == 5) {
            { std::wstring name(L"audio_categories/ducking/OnGamePause"); SoundManager::Get()->PlayOneShot(name, 0, false, 0); }
        }
        if (mode == 3) {
            { std::wstring name(L"VOambient"); SoundManager::Get()->SetCategoryPaused(name, true); }
            { std::wstring name(L"VOconversation"); SoundManager::Get()->SetCategoryPaused(name, true); }
            { std::wstring name(L"VOnarration"); SoundManager::Get()->SetCategoryPaused(name, true); }
        }
    } else {
        { std::wstring name(L"audio_categories/ducking/OnGamePause"); SoundManager::Get()->StopByPath(name); }
        { std::wstring name(L"VOambient"); SoundManager::Get()->SetCategoryPaused(name, false); }
        { std::wstring name(L"VOconversation"); SoundManager::Get()->SetCategoryPaused(name, false); }
        { std::wstring name(L"VOnarration"); SoundManager::Get()->SetCategoryPaused(name, false); }
    }
    pausedFlag.vf21(paused);
    secondPausedFlag.vf21(param2);
    if (paused) {
        if (param2) pausedSince = GetTickCount();
    } else if (pausedSince != 0) {
        pausedTotal += GetTickCount() - pausedSince;
    }
}
