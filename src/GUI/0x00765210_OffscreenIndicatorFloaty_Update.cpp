class CCObject;
class Stub {
public:
    char GetByte_0xC();
};

class FloatyTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* vf10();
};

class CCObject {
public:
    char pad0[0x4f8];
    Stub stub4F8;
    void GetOffscreenIndicatorPosition(int* outX, int* outY);
};

class CameraControllerExplore {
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
    virtual void vf34();
    virtual void vf38();
    virtual bool IsTacticalCamera();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
template<> class vector<void*> {
public:
    void push_back(void* v);
};
}

extern std::vector<void*> g_floatyBatchUpdateOffscreenIDs;
extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenTypes;
extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenXs;
extern std::vector<unsigned int> g_floatyBatchUpdateOffscreenYs;

class Floaty {
public:
    void Show();
    void Hide();
};

class OffscreenIndicatorFloaty : public Floaty {
public:
    void Update(float dt);
    char pad0[0x10];
    FloatyTarget* unk10;
    int unk14;
    char unk18;
    float countdown1C;
    char unk20;
    char pad21[0x2f];
    int unk50;
    int unk54;
};

// FUNCTION: 0x00765210
void OffscreenIndicatorFloaty::Update(float dt)
{
    float zero = 0.0f;
    if (countdown1C > zero) {
        dt = countdown1C - dt;
        countdown1C = dt;
        if (dt < 0.0f) {
            unk20 = 1;
            return;
        }
    }
    CCObject* obj = unk10->vf10();
    if (obj == 0) {
        return;
    }
    *(int*)&dt = 0;
    int a0 = 0;
    obj->GetOffscreenIndicatorPosition((int*)&dt, &a0);
    int gameMode = g_clientExoApp->GetGameMode();
    char cVar1 = obj->stub4F8.GetByte_0xC();
    int a1;
    bool show;
    if (cVar1 != 0) {
        a1 = 0;
        show = gameMode == 1 && g_clientExoApp->gameModeController->cameraController->IsTacticalCamera();
    } else {
        show = gameMode == 1;
        a1 = 1;
    }
    if (show) goto LAB_show;
    if (unk18 == 1) {
        Hide();
    }
    return;
LAB_show:
    if (unk18 == 0) {
        Show();
    }
    if (*(int*)&dt == unk50 && a0 == unk54) {
        return;
    }
    unk54 = a0;
    unk50 = *(int*)&dt;
    g_floatyBatchUpdateOffscreenIDs.push_back((void*)&unk14);
    g_floatyBatchUpdateOffscreenTypes.push_back(*(unsigned int*)&a1);
    g_floatyBatchUpdateOffscreenXs.push_back(*(unsigned int*)&dt);
    g_floatyBatchUpdateOffscreenYs.push_back(*(unsigned int*)&a0);
}

