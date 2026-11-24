#include "ECBase/ECString.h"

namespace SmartData {
class TokenHashMapStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(const ECBase::ECString& key, unsigned hash);
    virtual unsigned vf18(const ECBase::ECString& key);
};

class TokenManager {
public:
    int unk0;
    TokenHashMapStub TokenManager_data;
    void ClearObject(unsigned int hash);
    void SetObject(unsigned int hash, void* object);
    static TokenManager* Get();
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

class CCParty {
public:
    unsigned int GetHero();
};

class SaveLoadProxy {
public:
    bool ImportHeroFromSave(unsigned int a, unsigned int b, bool c, bool d);
};

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

class GUIPaperdoll {
public:
    void Refresh(void* hero, bool a, bool b);
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_UpdateHeroAppearanceMessage(int* msg);
};

}

__forceinline CClientExoApp* GetAppForCharGen() { return g_clientExoApp; }

// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->TokenManager_data.vf18(name));
}
static __forceinline void RegisterTokenObject(const ECBase::ECString& name, void* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(hash, object);
    tm->TokenManager_data.vf14(name, hash);
}

// FUNCTION: 0x00738550
bool GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage(int* msg)
{
    ClearToken(L"CharGenCreature");
    void* object = 0;
    SaveLoadProxy* slp = g_clientExoApp->saveLoadProxy;
    if (!slp->ImportHeroFromSave(msg[1], msg[2], true, msg[3] == 1)) {
        return false;
    }
    CClientExoApp* app = g_clientExoApp;
    CCParty* party = g_clientExoApp->GetParty();
    void* hero = (void*)app->GetCreatureById(party->GetHero());
    paperdoll110->Refresh(hero, false, true);
    if (hero != 0) {
        object = (char*)hero + 0x18;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}
