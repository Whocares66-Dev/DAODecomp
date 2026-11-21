// Candidate for 0x00694AE0 GameMode::Enter.
unsigned int __stdcall GetTickCount();

namespace std {
class wstring {
public:
    int unk0;
    wchar_t* ptr;
    int unk8[3];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

unsigned int Crc32Wide(void* data, int length);

class Subsystem {
public:
    virtual void v0();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xc8];
    Subsystem* subsystem;
};

class TokenRegistry {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Register(std::wstring* name, unsigned int crc);
};

namespace SmartData {
class TokenManager {
public:
    int unk0;
    TokenRegistry registry;
    static TokenManager* Get();
    void SetObject(unsigned int crc, void* obj);
};
}

class SaveLoadProxy {
public:
    char pad0[0x58];
    char savingAllowed;
    void PublishSavingEnabled();
};

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
};

extern CClientExoApp* g_clientExoApp;

class LodManager {
public:
    char pad0[0x24];
    float bandPassTimer;
};
extern LodManager g_lodManager;

class Input {
public:
    static Input* Get();
    int* AxisPair(int* a, int* b);
};

class GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    int pad0[(0x58 - 4) / 4];
    void* cameraRig;
    int modeNumber;
    unsigned char field_0x60;
    char pad1[3];
    int positionBlendFlag;
    unsigned char disablesSaving;
    unsigned char enablesSaving;
    float field_0x6C;
    unsigned int enterTime;
    float idleTime;
    int lastAxisX;
    int lastAxisY;
    char field_0x80;
    static float s_idleCursorSeconds;
};

// FUNCTION: 0x00694AE0
void GameMode::Enter()
{
    EclipseGame* game = EclipseGame::Get();
    ((void (__thiscall*)(void*))(*(void***)game->subsystem)[14])(game->subsystem);
    RegisterClass();
    {
        std::wstring name(L"GameMode");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        void* data = (name.capacity >= 8) ? (void*)name.ptr : (void*)&name.ptr;
        unsigned int crc = Crc32Wide(data, name.size);
        tm->SetObject(crc, this);
        tm->registry.Register(&name, crc);
    }
    SetLodBandEdges();
    g_lodManager.bandPassTimer = -1.0f;
    SaveLoadProxy* proxy;
    if (disablesSaving != 0) {
        proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
    } else {
        if (enablesSaving == 0) goto done;
        proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 1;
    }
    proxy->PublishSavingEnabled();
done:
    unsigned int t = GetTickCount();
    idleTime = s_idleCursorSeconds;
    enterTime = t;
    int key = 0x2b;
    int out[2];
    int* pair = Input::Get()->AxisPair(out, &key);
    lastAxisX = pair[0];
    lastAxisY = pair[1];
}

