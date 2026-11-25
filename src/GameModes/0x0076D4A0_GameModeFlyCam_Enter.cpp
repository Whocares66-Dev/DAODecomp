// Candidate for 0x0076D4A0 GameModeFlyCam::Enter.

// Reserve ECBase::ECString for the ABI declaration used by InputModes. Only
// the STL typedef spelling changes; basic_string itself is unaffected.
#define wstring VC8WideString
#include "Messages/MessageObserver.h"
#undef wstring
#include <windows.h>

#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer

namespace Standalone {
#include "Messages/MessageReceiver.h"
}

// InputModes.h models the VC8 containers rather than including the STL.
// The layout header omits the wide-literal constructor used by Enter.
// Declare the overload after the last field, without changing the layout.
#include "InputModes.h"

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}


class CameraRig;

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

class GameMode : public Messages::MessageObserver, public SmartData::Attr, public Messages::Observable {
public:
    GameMode(int a, void* b);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    int unk20[(0x58 - 0x28) / 4];
    CameraRig* cameraRig;
    int unk5C;
    int modeNumber;
    int unk60[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    GameModeFlyCam(int a, void* b);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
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
        ActivateInputMode(0, L"GameModeFlyCam");
    }
    cameraRig->SetCollisionMode(0, true);
    StubObj* s = g_graphics->GetStub();
    CamObj* c = s->GetDword_0xC0();
    c->SetClipPlanes(DAT_00AF7498, g_cameraFarClipDistance);
}
