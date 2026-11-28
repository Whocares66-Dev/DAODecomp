#include <string>
namespace std
{
template <> basic_string<wchar_t>::basic_string(const wchar_t *);
template <> basic_string<wchar_t>::~basic_string();
} // namespace std
#pragma strict_gs_check(on)
#include "GameModeLoadingData.h" // verified class header (tools/adopt.py)

namespace SmartData
{
class Attribute
{
  public:
    void *Get();
};
class TokenManager
{
  public:
    struct Inner
    {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual unsigned Hash(const std::wstring *s);
    };
    int pad0;
    Inner inner;
    static TokenManager *Get();
    void ClearObject(unsigned int hash);
};
} // namespace SmartData

class CCModule
{
  public:
    char pad0[4];
    SmartData::Attribute field_0x4;
};

class AIMaster
{
  public:
    void DeliverNow(void *a, void *b, int c, void *d);
    void Update(unsigned char p);
};

class CCParty
{
  public:
    unsigned GetHero();
};

class SaveGame
{
  public:
    void RecordStorySoFarLevelUp();
};

namespace GUI
{
class GUIPaperdoll
{
  public:
    void UpdateCharacterPortrait();
};
class GUIPaperdoll;
void __fastcall WriteHeroStatsXml(GUIPaperdoll *p);
class GUIScene
{
  public:
    static char typeinfo[0x10];
    char pad[0x110];
};
class GUICharGen : public GUIScene
{
  public:
    static char typeinfo[0x10];
    GUIPaperdoll *paperdoll;
};
} // namespace GUI

class IGUISystem
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void *GetScene(int i);
};

class GameMode;
class GameModeController
{
  public:
    char pad0[0x58];
    GameMode **modes;
};

class CDataArrays
{
  public:
    char pad0[0x20];
    void SetObject(int idx, void *obj);
    void SetInteger(int idx, int v);
};

class CScriptEvent : public CDataArrays
{
  public:
    CScriptEvent();
    int unk20;
    void *unk24;
    char pad1[0x50 - 0x28];
};

class OnlineFeatures
{
  public:
    void SendOnlineTelemetry(unsigned a, unsigned b, const std::wstring &s, int d);
};
#include "EclipseGame.h"

class CCCreature;
class CClientExoApp
{
  public:
    CCModule *GetModule();
    CCParty *GetParty();
    CCCreature *GetCreatureById(unsigned id);
    void SetGameMode(int mode, int force, void *data);
    char pad0[0x114];
    GameModeController *modeCtl;
    char pad1[0x14c - 0x118];
    SaveGame *saveGame;
    char pad2[0x158 - 0x150];
    IGUISystem *gui;
    char pad3[0x1ac - 0x15c];
    AIMaster *ai;
};

namespace Stub
{
struct S
{
    char GetByte_0xC();
};
} // namespace Stub

extern CClientExoApp *g_clientExoApp;
void *__cdecl __RTDynamicCast(void *inptr, long vfDelta, void *srcType, void *targetType, int isReference);

namespace GUI
{
class GUICharGenBase : public GUIScene
{
  public:
    bool HandleMessage_CharGenEndMessage(int *message);
};
} // namespace GUI

// Own a narrow-literal temporary using the game's constructor, which is not
// declared by the verified header (see CClientOptions::CreateGlobals).
class StringTemporary
{
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
    void FUN_004C4140(const char *text);

  public:
    __forceinline StringTemporary(const char *text)
    {
        FUN_004C4140(text);
    }
    __forceinline ~StringTemporary()
    {
        value().~basic_string();
    }
    __forceinline std::wstring &value()
    {
        return *reinterpret_cast<std::wstring *>(storage);
    }
};
static __forceinline void SendTelemetry()
{
    StringTemporary zero("0");
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4c415554, zero.value(), 0);
}

// Passing the token name by value preserves the original temporary stack order.
static __forceinline void ClearCreature(std::wstring name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->inner.Hash(&name));
}

// FUNCTION: 0x007FCA90
bool GUI::GUICharGenBase::HandleMessage_CharGenEndMessage(int *message)
{
    CCModule *mod = g_clientExoApp->GetModule();
    if (mod != 0)
    {
        if (message[2] == 0)
        {
            GameModeController *h = g_clientExoApp->modeCtl;
            GameMode *d = h->modes[9];
            GameModeLoadingData *g = new GameModeLoadingData(7, (char *)d + 0x90);
            g_clientExoApp->SetGameMode(9, 1, g);
        }
        else
        {
            if (message[1] == (int)g_clientExoApp->GetParty()->GetHero() && message[3] == 1)
            {
                SendTelemetry();
            }
        }
        void *attr = mod->field_0x4.Get();
        CScriptEvent *ev = new CScriptEvent();
        ev->unk24 = attr;
        ev->SetObject(0, (void *)message[1]);
        ev->unk20 = 0x3b;
        ev->SetInteger(0, message[2]);
        ev->SetInteger(1, message[3]);
        g_clientExoApp->ai->DeliverNow(attr, attr, 10, ev);
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0)
        {
            if (g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCCreature *cr = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
                if (cr != 0)
                {
                    if (!((Stub::S *)((char *)cr + 0xb84))->GetByte_0xC() &&
                        message[1] == (int)g_clientExoApp->GetParty()->GetHero() && message[3] == 1)
                    {
                        if (message[2] != 0)
                        {
                            g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                            goto L12;
                        }
                    }
                    else
                    {
                        if (message[2] != 0)
                            goto end;
                    }
                    g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                    IGUISystem *gs = g_clientExoApp->gui;
                    if (gs != 0)
                    {
                        GUI::GUICharGen *sc = (GUI::GUICharGen *)__RTDynamicCast(
                            gs->GetScene(1), 0, GUI::GUIScene::typeinfo, GUI::GUICharGen::typeinfo, 0);
                        if (sc != 0 && sc->paperdoll != 0)
                        {
                            sc->paperdoll->UpdateCharacterPortrait();
                            GUI::WriteHeroStatsXml(sc->paperdoll);
                        }
                    }
                }
            }
        }
    L12:
        if (message[2] == 0)
            g_clientExoApp->ai->Update(0);
    }
end:
    ClearCreature(L"CharGenCreature");
    return true;
}
