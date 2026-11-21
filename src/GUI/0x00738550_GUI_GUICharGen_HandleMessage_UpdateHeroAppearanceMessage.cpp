namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* c_str() const { return capacity >= 8 ? ptr : buf; }
    int pad0;
    union {
        const wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned mysize;
    unsigned capacity;
};
}

namespace SmartData {
class TokenHashMapStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(const std::wstring& key, unsigned hash);
    virtual unsigned vf18(const std::wstring& key);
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

// FUNCTION: 0x00738550
bool GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage(int* msg)
{
    void* object = 0;
    {
        std::wstring key(L"CharGenCreature");
        object = 0;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int hash = tm->TokenManager_data.vf18(key);
        tm->ClearObject(hash);
    }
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
    {
        std::wstring key2(L"CharGenCreature");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int hash = Crc32Wide(key2.c_str(), key2.mysize);
        tm->SetObject(hash, object);
        tm->TokenManager_data.vf14(key2, hash);
    }
    return true;
}
