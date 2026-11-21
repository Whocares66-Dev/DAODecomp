#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(std::wstring* dest, const wchar_t* format, ...);
};
}

class Inventory;
class Money;
namespace SmartData {
template<class T> class Attribute { public: T Get() const; };
}
class Money {
public:
    char pad0[0x90];
    SmartData::Attribute<int> total;
    __forceinline int GetTotal() const { return total.Get(); }
};

class Inventory {
public:
    char pad0[0x28];
    SmartData::Attribute<Money*> money;
};

class CCCreature {
public:
    char pad0[0xbf0];
    SmartData::Attribute<Inventory*> inventory;
    __forceinline const SmartData::Attribute<Money*>& GetMoneyAttribute() const
    {
        return inventory.Get()->money;
    }
};

class CCParty {
public:
    unsigned int GetHero();
};

class Stub {
public:
    double GetFloat_0xC();
};

class IGUISystem {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void* unk60(int);
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* s, int c);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class MusicController {
public:
    char pad0[0x94];
    bool unk94;
    __forceinline void SetShowCredits(bool enabled) { unk94 = enabled; }
};

class SoundManager {
public:
    static SoundManager* Get();
    char pad0[0x120];
    MusicController* musicController;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    void ReturnToStartMenu(int showCredits);
    char pad0[0x158];
    IGUISystem* guiSystem;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWSTARTMENU(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066A5A0
int ScriptCommand::SHOWSTARTMENU(int, int argc)
{
    int flag = 0;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    if (SoundManager::Get()->musicController != 0) {
        MusicController* controller = SoundManager::Get()->musicController;
        controller->SetShowCredits(flag != 0);
    }
    g_clientExoApp->ReturnToStartMenu(flag != 0);
    if (flag != 0) {
        if (EclipseGame::Get() != 0) {
            std::wstring s;
            CCCreature* c = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
            if (c != 0) {
                if (c->inventory.Get() != 0) {
                    if (c->GetMoneyAttribute().Get() != 0) {
                        ECBase::ECString::Format(&s, L"%d", c->GetMoneyAttribute().Get()->GetTotal());
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474d4e59, &s, 0);
                    }
                }
            }
            IGUISystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) {
                void* o = gs->unk60(0);
                if (o != 0) {
                    double f = ((Stub*)((char*)o + 0xc4))->GetFloat_0xC();
                    ECBase::ECString::Format(&s, L"%.2f", f);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x51534143, &s, 0);
                }
            }
        }
    }
    return 0;
}
