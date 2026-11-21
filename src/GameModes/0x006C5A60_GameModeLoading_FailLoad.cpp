// Candidate for 0x006C5A60 GameModeLoading::FailLoad. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char pad[0x1c];
};
}

namespace ECBase {
class ECString {
public:
    ECString* Assign(const wchar_t* s);
    ECString& operator=(const wchar_t* s) { return *Assign(s); }
    int pad;
};
}

class LocString {
public:
    void* SetStringId(unsigned int stringId);
};

class PopupData {
public:
    PopupData();
    int pad0[0x164 / 4];
};

class GameModePregameData {
public:
    GameModePregameData(int a, PopupData* b) : field4(a), field8(b) {}
    virtual void FreeContents();
    int field4;
    PopupData* field8;
};

class CClientExoApp {
public:
    void UnloadModule();
    void DeleteSaveGame();
    void SetGameMode(int mode, int force, void* data);
};
extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
};

class GameModeLoadingState {
public:
    int failCode;
};

class GameModeLoading : public GameMode {
public:
    void FailLoad(int code);
    int pad0[(0x130 - 4) / 4];
    GameModeLoadingState* state;
};

// FUNCTION: 0x006C5A60
void GameModeLoading::FailLoad(int code)
{
    GameModeLoadingState* st = state;
    unsigned int stringId = 0;
    switch (GetLoadKind()) {
    case 2:
    case 8:
        stringId = 0x609f6;
        break;
    case 4:
    case 5:
    case 7:
        stringId = 0x609f8;
        break;
    }
    std::wstring text;
    ECBase::ECString& str = *(ECBase::ECString*)&text;
    switch (code) {
    case 0x11: str = L"COULD NOT LOAD IFO"; break;
    case 0x12: str = L"LOAD AREA FAILED"; break;
    case 0x21: stringId = 0x5b697; str = L"BAD SAVE GAME"; break;
    case 0x22: stringId = 0x609f7; str = L"VERSION MISMATCH"; break;
    case 0x23: stringId = 0x609f7; str = L"FAILED CHARACTER LOAD"; break;
    }
    g_clientExoApp->UnloadModule();
    g_clientExoApp->DeleteSaveGame();
    st->failCode = code;
    SetLoadKind(0);
    PopupData* popup = 0;
    if (stringId != 0) {
        popup = new PopupData();
        ((LocString*)popup)->SetStringId(stringId);
        *((char*)popup + 0x138) = 0;
        ((LocString*)((char*)popup + 0x28))->SetStringId(0x4f76b);
        ((ECBase::ECString*)((char*)popup + 0xc8))->Assign(L"GUI.DialogBoxClosed");
    }
    GameModePregameData* data = new GameModePregameData(-1, popup);
    g_clientExoApp->SetGameMode(8, 0, data);
}
