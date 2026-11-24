#include "ECBase/ECString.h"
// Candidate for 0x00738410 GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage


namespace SmartData {
class TokenObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Store(ECBase::ECString* s, unsigned int hash);
    virtual unsigned int Lookup(ECBase::ECString* s);
};

class TokenManager {
public:
    int unk0;
    TokenObject inner4;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    void SetObject(unsigned int hash, void* obj);
};

class Attribute {
public:
    int Get();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
}
#define DAOH_HAS_SmartData_Attribute
#include <GUI/GUIPaperdoll.h>
namespace GUI {

class GUICharGen {
public:
    int pad0[0xc0 / 4];
    int unkC0;
    char pad1[0x4c];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_CharGenResetCreatureMessage(void* msg);
};
}

class CCParty {
public:
    unsigned int GetHero();
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* unk58;
    void ResetForCharGen();
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->inner4.Lookup((ECBase::ECString*)&name));
}
static __forceinline void RegisterTokenObject(const ECBase::ECString& name, void* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = Crc32Wide((void*)name.c_str(), (int)name.size());
    tm->SetObject(h, object);
    tm->inner4.Store((ECBase::ECString*)&name, h);
}

// FUNCTION: 0x00738410
bool GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage(void* msg)
{
    ClearToken(L"CharGenCreature");
    void* object = 0;
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        player->ResetForCharGen();
    }
    CCParty* party = player->unk58;
    CClientExoApp* app = g_clientExoApp;
    unsigned int id = party->GetHero();
    int hero = app->GetCreatureById(id);
    unkC0 = ((SmartData::Attribute*)((char*)hero + 4))->Get();
    paperdoll110->Refresh((void*)hero, true, true);
    if (hero != 0) {
        object = (char*)hero + 0x18;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}
