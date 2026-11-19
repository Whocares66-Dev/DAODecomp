// Candidate for 0x00738410 GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage

namespace std {
class wstring {
public:
    int pad0;
    const wchar_t* bxPtr;
    int pad8[3];
    unsigned mysize;
    unsigned myres;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class TokenObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Store(std::wstring* s, unsigned int hash);
    virtual unsigned int Lookup(std::wstring* s);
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

// FUNCTION: 0x00738410
bool GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage(void* msg)
{
    void* object;
    {
        std::wstring name(L"CharGenCreature");
        object = 0;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int hash = tm->inner4.Lookup(&name);
        tm->ClearObject(hash);
    }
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
    std::wstring name2(L"CharGenCreature");
    SmartData::TokenManager* tm2 = SmartData::TokenManager::Get();
    const wchar_t* p = name2.bxPtr;
    if (name2.myres < 8) {
        p = (const wchar_t*)((char*)&name2 + 4);
    }
    unsigned int h2 = Crc32Wide((void*)p, (int)name2.mysize);
    tm2->SetObject(h2, object);
    tm2->inner4.Store(&name2, h2);
    return true;
}
