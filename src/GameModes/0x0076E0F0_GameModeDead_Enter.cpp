#pragma inline_depth(1)
#include <windows.h>
#include <string.h>
#define __forceinline __declspec(noinline)
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
#include "CResARE.h"  // verified class header (tools/adopt.py)
// The input-mode header's legacy STL declarations require their own namespace.
#include <utility>
namespace InputModesStd { using ::std::pair; }
#define std InputModesStd
#include "InputModes.h"
#undef std

#include "ResRef.h"

#pragma pack(push, 1)
struct __declspec(align(4)) TelemetryLocals {
    char gap[3]; char copy[sizeof(ResRef)]; ECBase::ECString text;
    inline TelemetryLocals() {}
    inline ~TelemetryLocals() {}
};
#pragma pack(pop)
#include "CGameObject.h"

class CCArea : public CGameObject, public CResARE {
public:
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

class SaveLoadProxy {
public:
    void ChooseHeroAndRefreshSaves();
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned lo, unsigned hi, const ECBase::ECString* buf, int zero);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CCreature { public: int pad0[0x120 / 4]; float x, y, z; };
class IGUISystem { public:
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void NoOp_100();
};

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    int pad154;
    IGUISystem* guiSystem;
    CCModule* GetModule();
    CCreature* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    void Enter();
    char pad0[0x58];
    CameraRig* cameraRig;
};

struct GameModeName : ECBase::ECString {
    inline GameModeName(const wchar_t* s) : ECBase::ECString(s) {}
    inline ~GameModeName() {}
};

class GameModeDead : public GameMode {
public:
    void Enter();
};

// FUNCTION: 0x0076E0F0
void GameModeDead::Enter()
{
    struct { int slot; float a, b, c; } position;
    if (EclipseGame::Get() != 0) {
        TelemetryLocals local;
        CCreature* creature = g_clientExoApp->GetControlledCreature();
        position.a = creature->z;
        position.b = creature->y;
        position.c = creature->x;
        CCModule* module = g_clientExoApp->GetModule();
        CCArea* area = module->CurrentArea();
        unsigned address = (unsigned)area; address += 0x18; memcpy(local.copy, (const void*)(address + 0x68), sizeof(ResRef));
        ECBase::ECString::Format(&local.text, (unsigned short*)L"%hs/%.2f/%.2f/%.2f",
                                 reinterpret_cast<ResRef*>(local.copy)->GetBuffer(), (double)position.c, (double)position.b, (double)position.a);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(
            0x47414d45, 0x43505444, &local.text, 0);
    }
    GameMode::Enter();
    this->cameraRig->SetCollisionMode(0, true);
    g_clientExoApp->saveLoadProxy->ChooseHeroAndRefreshSaves();
    g_clientExoApp->guiSystem->NoOp_100();
    GameModeName name(L"GameModeDead");
    position.slot = 0;
    static_cast<InputModes*>(InputModes::Get())->Activate(
        &position.slot, reinterpret_cast<InputModesStd::wstring*>(&name));
}





