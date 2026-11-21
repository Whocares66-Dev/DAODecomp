#define STDWSTRING_GS_BUFFER
#include <LocString.h>

namespace Messages {
class GameMessage {
public:
    virtual ~GameMessage();
};
}

class ImportHeroMessage : public Messages::GameMessage {
public:
    int unk4;
    int unk8;
};

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad4[0x54 / 4];
};

class TokenObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Store(const std::wstring& name, unsigned int hash);
    virtual unsigned int Lookup(const std::wstring& name);
};

class TokenManager {
public:
    int unk0;
    TokenObject inner4;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    void RegisterToken(const std::wstring& name, SmartObject* value);
};

template<class T> class Attribute {
public:
    T* Get();
    int pad0[0x34 / 4];
};
}

class TlkString : public LocString {};

class CGameObject {
public:
    virtual ~CGameObject();
    int pad4[5];
};

class CCObject : public CGameObject, public SmartData::SmartObject {
public:
    char pad70[0xd4 - 0x70];
    SmartData::Attribute<TlkString> nameAttribute;
    char pad108[0x440 - 0x108];
};

class CCCreature : public CCObject {
public:
    char pad440[0x7b4 - 0x440];
    bool modelBuildAllowed;
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int category, unsigned int event, const std::wstring& text, int flags);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CCParty {
public:
    unsigned int GetHero();
};

class GameModeController {
public:
    int GetGameMode();
};

class SaveLoadProxy {
public:
    bool ImportHeroFromSave(int first, int second, bool preview, bool importHero);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad118[0x150 - 0x118];
    SaveLoadProxy* saveLoadProxy;
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIPaperdoll {
public:
    void Refresh(CCCreature* hero, bool loadPreset, bool noPoseSync);
};

class GUICharGen {
public:
    char pad0[0x110];
    GUIPaperdoll* paperdoll110;
    bool HandleMessage_ImportHeroMessage(const ImportHeroMessage& msg);
};
}

// FUNCTION: 0x007386B0
bool GUI::GUICharGen::HandleMessage_ImportHeroMessage(const ImportHeroMessage& msg)
{
    {
        std::wstring key(L"CharGenCreature");
        SmartData::TokenManager* manager = SmartData::TokenManager::Get();
        manager->ClearObject(manager->inner4.Lookup(key));
    }
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    if (!proxy->ImportHeroFromSave(msg.unk4, msg.unk8, false, true)) {
        return false;
    }

    CClientExoApp* app = g_clientExoApp;
    CCParty* party = g_clientExoApp->GetParty();
    CCCreature* hero = app->GetCreatureById(party->GetHero());
    if (!hero) {
        return false;
    }
    if (paperdoll110) {
        paperdoll110->Refresh(hero, false, true);
    }
    {
        std::wstring key(L"CharGenCreature");
        SmartData::TokenManager::Get()->RegisterToken(key, hero);
    }
    if (EclipseGame::Get()) {
        std::wstring name(*hero->nameAttribute.Get()->GetText());
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'PIMP', name, 0);
    }
    if (g_clientExoApp->gameModeController->GetGameMode() == 11) {
        hero->modelBuildAllowed = true;
    }
    return true;
}
