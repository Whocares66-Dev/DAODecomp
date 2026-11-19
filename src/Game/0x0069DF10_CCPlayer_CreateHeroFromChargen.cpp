#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class SaveGame {
public:
    void GetPlayerCharCharStruct(void* outHandle);
    void GetPartyListStruct(void* outHandle);
};

class CCreature {
public:
    virtual void Slot0(int flag);
    SmartData::Attribute attr4;
};

class CCHero {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    char pad1[0x26c - 5];
    std::wstring name;
    unsigned char flag288;
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute field_0x4;
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int type;
    int creator;
    int target;
    char pad1[0x50 - 0x2c];
};

class CCParty {
public:
    unsigned int GetHero();
    int GetActiveCount();
    void SetFollowerState(unsigned int id, int state);
    void LoadFromSave(void* savedParty);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetObjectById(unsigned int id);
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCPlayer {
public:
    int CreateHeroFromChargen(void* saveGame, bool appearanceOnly);
    void DestroyParty();
    CCParty* CreateParty(unsigned int arg);
    CCHero* CreateHero(unsigned int arg, void* record, void* arg3);
    void RaiseEntryEvents(void* creature);
    char pad0[0x60];
    int playerId;
};

// FUNCTION: 0x0069DF10
int CCPlayer::CreateHeroFromChargen(void* saveGame, bool appearanceOnly)
{
    int result = 1;
    int charH[3];
    int partyH[3];
    SaveGame* save = (SaveGame*)saveGame;
    save->GetPlayerCharCharStruct(charH);
    if (charH[0] == 0) {
        return 0;
    }
    save->GetPartyListStruct(partyH);
    if (partyH[0] == 0) {
        return 0;
    }
    CClientExoApp* app = g_clientExoApp;
    int creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
    if (creature != 0) {
        ((CCreature*)creature)->Slot0(1);
    }
    this->DestroyParty();
    CCParty* party = this->CreateParty(0xffffffff);
    CCHero* hero = this->CreateHero(0xffffffff, charH, 0);
    if (party->GetActiveCount() == 0) {
        if (hero != 0) {
            {
                std::wstring tmp(L"player_core");
                hero->name = tmp;
                hero->flag288 = 1;
            }
            party->SetFollowerState(hero->attr4.Get(), 1);
        }
        if (party->GetActiveCount() == 0) {
            return 0;
        }
    }
    if (!appearanceOnly && party != 0) {
        party->LoadFromSave(partyH);
    }
    app = g_clientExoApp;
    int obj = app->GetObjectById(g_clientExoApp->GetParty()->GetHero());
    if (hero == 0 || obj != (int)hero) {
        result = 0;
    } else if (!appearanceOnly) {
        this->RaiseEntryEvents((void*)obj);
        CCModule* mod = g_clientExoApp->GetModule();
        if (mod != 0) {
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x35;
            ev->creator = ((CCreature*)obj)->attr4.Get();
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, this->playerId, mod->field_0x4.Get(), 10, (int)ev);
        }
    }
    return result;
}
