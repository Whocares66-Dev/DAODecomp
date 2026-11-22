// These standalone headers describe older, incompatible receiver/observer
// declarations. Keep their declarations separate from MessageObserver's bases.
namespace StandaloneMessages {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"

namespace SmartData {

class SmartObject : public Messages::MessageObserver, public IAttribute, public StandaloneMessages::Messages::Observable {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    GameMode(const GameMode& other);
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
    virtual void ModeSlot48();
    virtual void vf4C();
    virtual bool vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    int pad0[(0x58 - 0x24) / 4];
    void* cameraRig;
    int modeNumber;
    unsigned char field_0x60;
    char pad1[3];
    int positionBlendFlag;
    char disablesSaving;
    unsigned char enablesSaving;
    float field_0x6C;
    unsigned int enterTime;
    float idleTime;
    int lastAxisX;
    int lastAxisY;
    char field_0x80;
};

class LodManager {
public:
    void Update(float deltaTime);
};

class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void Update(float dt);
};

class CCModule {
public:
    int Update(float dt);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
extern LodManager g_lodManager;

// FUNCTION: 0x00694640
void GameMode::Update(float dt)
{
    UpdateCamera(dt);
    if (ShouldUpdateLod()) {
        g_lodManager.Update(dt);
    }
    UpdateInputContext();
    UpdateCursorShape(dt);
    CAmbientDialogManager::Get()->Update(dt);
    if (g_clientExoApp->GetModule() != 0) {
        if (vf50()) {
            g_clientExoApp->GetModule()->Update(dt);
        }
    }
}
