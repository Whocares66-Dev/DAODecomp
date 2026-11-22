#include "GameModeRequest.h"

#include "Messages/MessageObserver.h"

namespace SmartData {
template<class T, class A, class B, class C> class Attribute {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    int Get();
    ~Attribute();
    int pad[3];
};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttribute;

struct RequestFields {
    unsigned mode;
    int filedInMode, force;
    GameModeData* data;
    RequestFields() : mode(-1), filedInMode(-1), force(0), data(0) {}
};

namespace Math {
struct SineFade {
    float start;
    float target;
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    int pad1C[15];
};
}

class CDataArrays {
public:
    void SetObject(unsigned index, unsigned obj);
    void SetInteger(unsigned index, int value);
    char pad0[0x20];
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned creator;
    char pad28[0x28];
};

class CCModule {
public:
    char pad0[4];
    IntAttribute attr;
};

class IGUISystem {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D();
};

class AIMaster {
public:
    int DeliverNow(unsigned a, unsigned b, int msg, void* ev);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x158];
    IGUISystem* guiSystem;
    char pad15c[0x50];
    AIMaster* aiMaster;
};

class CameraControllerExplore;

class CameraRig {
public:
    void ClearBehaviours();
};

class GameMode {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02();
    virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void Enter();
    virtual int Leave(int mode);
    virtual void vf08(); virtual void vf09(); virtual void vf0A();
    virtual void vf0B(); virtual void vf0C();
    virtual short GetLoadKind();
    char pad0[0x5c - 4];
    int modeNumber;
    __forceinline int GetModeNumber() const { return modeNumber; }
};

class Stub {
public:
    bool VectorEmpty_Shift4();
    static bool ReturnFalse();
};

extern CClientExoApp* g_clientExoApp;

class GameModeController : public SmartData::SmartObject {
public:
    GameModeController(const GameModeController& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    bool TakeRequest(GameModeRequest* req, char* a, char* b);
    void ClearRequests();
    void SwitchMode();
    __forceinline void SetSwitchFields(int mode, int filed, int force) {
        currentMode = mode;
        requestedFromMode = filed;
        requestForce = force;
        clearedAtSwitch = 0;
        currentModeAttribute.Set(mode);
    }
    GameMode** modes;
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    IntAttribute currentModeAttribute;
    GameMode* currentModeObject;
    volatile int currentMode;
    volatile int requestedFromMode;
    volatile int requestForce;
    int clearedAtSwitch;
    int previousMode;
    GameModeRequest baseRequest;
    std::vector<GameModeRequest> requestQueue;
    int field_0xAC;
    Math::SineFade roofFade;
    int roofFadeValueCopy;
    int roofFadeFlags;
};

// FUNCTION: 0x00641D30
void GameModeController::SwitchMode() {
    RequestFields local_2c;
    GameModeData* piVar12;
    char a = 0, b = 0;
    const int none = -1;
    if (!TakeRequest((GameModeRequest*)&local_2c, (char*)&a, (char*)&b)) {
        return;
    }
    unsigned iVar13 = local_2c.mode;
    if (currentModeObject != 0) {
        previousMode = currentModeObject->GetModeNumber();
        currentModeObject->Leave(iVar13);
        if (!b && !reinterpret_cast<Stub*>(&requestQueue)->VectorEmpty_Shift4()) {
            RequestFields req2;
            if (TakeRequest((GameModeRequest*)&req2, (char*)&a, (char*)&b)) {
                ((GameModeRequest*)&local_2c)->FreeData();
                local_2c.filedInMode = req2.filedInMode;
                local_2c.force = req2.force;
                iVar13 = req2.mode;
                piVar12 = req2.data;
            } else piVar12 = local_2c.data;
        } else piVar12 = local_2c.data;
    } else {
        previousMode = none;
        piVar12 = local_2c.data;
    }
    Stub::ReturnFalse();
    SetSwitchFields(iVar13, local_2c.filedInMode, local_2c.force);
    if (iVar13 == -1) {
        if (piVar12 != 0) {
            piVar12->Slot0();
            piVar12->Slot1(1);
        }
        currentModeObject = 0;
    } else {
        currentModeObject = modes[iVar13];
        cameraRig->ClearBehaviours();
        currentModeObject->Enter();
        if (iVar13 == 9) {
            if (currentModeObject->GetLoadKind() != 3) {
                ClearRequests();
            }
        } else if (iVar13 == 8) {
            ClearRequests();
        }
    }
    if (!b) {
        ((RequestFields*)&baseRequest)->force = 0;
    }
    g_clientExoApp->guiSystem->vf4D();
    CCModule* module = g_clientExoApp->GetModule();
    CDataArrays* ev = 0;
    if (module != 0) {
        CScriptEvent* p = new CScriptEvent();
        ev = p;
        p->type = 0x3c;
        p->creator = module->attr.Get();
        ev->SetObject(0, module->attr.Get());
        ev->SetInteger(0, iVar13);
        ev->SetInteger(1, previousMode);
        g_clientExoApp->aiMaster->DeliverNow(module->attr.Get(), module->attr.Get(), 10, ev);
    }
    Stub::ReturnFalse();
}
