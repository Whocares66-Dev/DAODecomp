// Candidate for 0x00692450 GameModeCutscene::Leave.

namespace std {
struct wstring {
    int allocator;
    wchar_t buf[8];
    unsigned int size;
    int capacity;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
// Opaque string storage; construction and destruction forward to the string implementation.
class ECString {
public:
    int pad[7];
    __forceinline ECString(const wchar_t* s) {
        ((std::wstring*)this)->std::wstring::wstring(s);
    }
    __forceinline ~ECString() {
        ((std::wstring*)this)->std::wstring::~wstring();
    }
};
}

class Vector3 {
public:
    float v[3];
    void* CopyXYZ(void* src);
};

namespace Math { struct __declspec(align(16)) Vector4f {
    float x,y,z,w;
    Vector4f(const Vector3& v) { ((Vector3*)this)->CopyXYZ((void*)&v); }
}; }
struct Quaternion { float x, y, z, w; };

class CutscenePlayer {
public:
    std::wstring GetEndScript();
    ~CutscenePlayer();
};

class CameraRig {
public:
    void SetPosition(const Math::Vector4f* p, float seconds, int ease);
    void SetOrientation(const Quaternion* q, float seconds, int ease);
    void SetFOV(float fov, float seconds, int ease);
};

class GameMode {
public:
    void Leave(int arg);
    char pad0[0x58];
    CameraRig* cameraRig;
};

class GameModeCutscene : public GameMode {
public:
    char pad0[0x84 - 0x5c];
    Vector3 savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    int pad1[10];
    int pad2;
    CutscenePlayer* player;
    CutscenePlayer* pendingPlayer;
    void ClearSubtitle(ECBase::ECString* text);
    void Leave(int arg);
};

class GfxDevice {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64();
};

class IGUISystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
};

class GameModeController {
public:
    void RequestCameraReset();
    void ShowRoofsForScene(bool restore);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    IGUISystem* guiSystem;
    void SetWorldClocksStopped(bool paused);
};

class EclipseGame {
public:
    char pad0[0x158];
    unsigned int field158;
    static EclipseGame* Get();
    void Shutdown();
};

class TokenObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned int Hash(ECBase::ECString* s);
};

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    char pad0[4];
    TokenObj inner;
};
}

class InputModes {
public:
    static InputModes* Get();
    void Deactivate(int* slot, void* name);
};

class CVirtualMachine {
public:
    void RunScript(std::wstring* script, int a, int b, int c);
};

extern GfxDevice* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

// FUNCTION: 0x00692450
void GameModeCutscene::Leave(int arg)
{

    g_graphics->v64();
    cameraRig->SetPosition(&Math::Vector4f(savedCameraPosition), 0.0f, 0);
    cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    {
        ECBase::ECString empty(L"");
        ClearSubtitle((ECBase::ECString*)&empty);
    }
    std::wstring script(player == 0 ? std::wstring() : player->GetEndScript());
    if (player) {
        delete player;
        player = 0;
    }
    if (script.size != 0) {
        g_pVirtualMachine->RunScript(&script, -1, 0, -1);
    }
    g_clientExoApp->SetWorldClocksStopped(false);
    g_clientExoApp->guiSystem->v35();
    {
        ECBase::ECString cutscene(L"Cutscene");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = tm->inner.Hash(&cutscene);
        tm->ClearObject(h);
    }
    {
        ECBase::ECString name(L"GameModeCutscene");
        int slot = 0;
        InputModes::Get()->Deactivate(&slot, &name);
    }
    ((GameModeController*)this)->RequestCameraReset();
    g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    GameMode::Leave(arg);
    if (EclipseGame::Get()->field158 > 0) {
        EclipseGame::Get()->Shutdown();
    }
}




