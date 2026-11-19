// Candidate for 0x0076D4A0 GameModeFlyCam::Enter.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0[7];
};
}

class CameraRig;

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual ~Observable() {}
    virtual void AddObserver(void* o);
};
}

namespace SmartData {
class Attr {
public:
    virtual void vfAttr();
    virtual ~Attr() {}
};
}

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

class InputModes {
public:
    static void* Get();
    void Activate(int* slot, std::wstring* name);
};

class GameMode : public Messages::MessageObserver, public SmartData::Attr, public Messages::Observable {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    int unk20[(0x58 - 0x24) / 4];
    CameraRig* cameraRig;
    int unk5C;
    int modeNumber;
    int unk60[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    GameModeFlyCam(int a, void* b);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

class CamObj {
public:
    virtual void s0();
    virtual void s4();
    virtual void s8();
    virtual void s12();
    virtual void s16();
    virtual void s20();
    virtual void SetClipPlanes(float nearPlane, float farPlane);
};

class StubObj {
public:
    CamObj* GetDword_0xC0();
};

class GfxDevice {
public:
    virtual void s0();
    virtual void s4();
    virtual void s8();
    virtual void s12();
    virtual void s16();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s32();
    virtual StubObj* GetStub();
};

extern GfxDevice* g_graphics;
extern float g_cameraFarClipDistance;
extern float DAT_00AF7498;

// FUNCTION: 0x0076D4A0
void GameModeFlyCam::Enter()
{
    GameMode::Enter();
    {
        std::wstring name(L"GameModeFlyCam");
        int slot = 0;
        ((InputModes*)InputModes::Get())->Activate(&slot, &name);
    }
    cameraRig->SetCollisionMode(0, true);
    StubObj* s = g_graphics->GetStub();
    CamObj* c = s->GetDword_0xC0();
    c->SetClipPlanes(DAT_00AF7498, g_cameraFarClipDistance);
}
