#include "TutorialControl.h"
#include "CClientOptions.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CScriptEvent.h"
#include "SaveLoadProxy.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "ConsumeTutorialMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Stub.h"
#include "ECBase/ECString.h"

extern CClientOptions* g_ClientOptions;

static __forceinline void PushInputMode(const ECBase::ECString& name)
{
    InputModes::Get()->Push(&name);
}

static __forceinline void DeliverEvent(CCObject* creature, CScriptEvent*& ev, const ECBase::ECString& script)
{
    creature->DeliverEventScript(ev, const_cast<ECBase::ECString*>(&script));
}

static __forceinline void MarkAsSeen(CClientOptions* opt, int mode)
{
    unsigned bit = 1u << (mode - 1);
    int marked = opt->attr1C8.Get() | bit;
    opt->attr1C8.Set(marked);
}

inline Messages::Private::MessageHandler::MessageHandler() {}

extern unsigned int DAT_00C35034;

extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<TutorialControl, ConsumeTutorialMessage,
    &TutorialControl::HandleMessage> TutorialHandler;

template<> inline TutorialHandler::MemberFunctionMessageHandler()
{
    typedef bool (TutorialControl::*Callback)(const ConsumeTutorialMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &TutorialControl::HandleMessage_ConsumeTutorialMessage;
}

class TutorialSubobject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetEnabled(unsigned char enabled);
};

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void CallRefresh(int id, const ECBase::ECString& layer, const ECBase::ECString& arg);
};

extern CClientExoApp* g_clientExoApp;

class CScriptTarget {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21(int value);
};

class ScriptBackend {
public:
    int pad0[0x8c / 4];
    CScriptTarget target;
    int unk90[(0x9c - 0x8c - 4) / 4];
    int unk9c;
    int unka0;
    void ForScript_BeginTrainingStep(int a, int b, int c);
};

// FUNCTION: 0x00692E60
void TutorialControl::SetEnabled(unsigned char enabled)
{
    TutorialSubobject* s = (TutorialSubobject *)(&attr74);
    unsigned char cur = ((Stub*)s)->GetByte_0xC();
    if (enabled != cur) {
        s->SetEnabled(enabled);
    }
}

// FUNCTION: 0x00692E90
void TutorialControl::ForScript_SetTrainingMode(int mode)
{
    while (mode != 0) {
        CClientOptions* opt = g_ClientOptions;
        if (!opt->attr98.Get()) {
            mode = 0;
        } else if (mode > 32) {
            mode = 0;
            break;
        }
        unsigned bit = 1u << (mode - 1);
        if (!(bit & opt->attr1C8.Get())) break;
        mode = 0;
    }
    if (mode == i88) return;

    attr8c.Set(0);
    i9c = 0;
    ia0 = 0;
    if (i88) {
        MarkAsSeen(g_ClientOptions, i88);
        g_ClientOptions->SaveToDragonAgeIni();
        g_ClientOptions->CopyToSaved(true);
    }
    if (mode) {
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1) {
            g_clientExoApp->SetPaused(true, false);
            PushInputMode(L"TrainingTutorialMode");
        }
        i88 = mode;
        CCCreature* creature = g_clientExoApp->GetControlledCreature();
        if (creature) {
            CScriptEvent* ev = new CScriptEvent;
            ev->type = 0x423;
            ev->SetInteger(0, mode);
            DeliverEvent(creature, ev, L"genev_tutorial");
        }
    } else {
        i88 = 0;
        GUI::DragonAgeGUISystem* gui = static_cast<GUI::DragonAgeGUISystem*>(g_clientExoApp->guiSystem);
        if (gui) gui->SetAllGuiHighlights(false);
        InputModes::Get()->Pop(L"TrainingTutorialMode");
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1) {
            g_clientExoApp->SetPaused(false, false);
        } else if (gm == 3) {
            GameMode* m = g_clientExoApp->gameModeController->modes[3];
            if (m) *((unsigned char*)m + 0x94) = 0;
        } else if (gm == 11) {
            GameMode* m = g_clientExoApp->gameModeController->modes[11];
            if (m) *((unsigned char*)m + 0x85) = 0;
        } else if (gm == 12) {
            GUI::GUIScene* window = g_clientExoApp->guiSystem->Scene(0x1b);
            if (window) *((unsigned char*)window + 0xc0) = 0;
        }
    }
    g_clientExoApp->saveLoadProxy->PublishSavingEnabled();
    g_clientExoApp->guiSystem->OnGameModeChanged();
}

// FUNCTION: 0x00693190
void ScriptBackend::ForScript_BeginTrainingStep(int a, int b, int c)
{
    unk9c = b;
    unka0 = c;
    target.vfunc21(a);
    GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0) {
        gui->SetAllGuiHighlights(false);
    }
}

// FUNCTION: 0x006931E0
void TutorialControl::RefreshPopup()
{
    GuiSystem* gui = (GuiSystem *)(g_clientExoApp->guiSystem);
    if (gui != 0) {
        gui->CallRefresh(0x1e, L"PopupLayer.RefreshTrainingTutorial", L"");
    }
}

// FUNCTION: 0x006938D0
void TutorialControl::RegisterHandler_ConsumeTutorialMessage()
{
    TutorialHandler* handler = new TutorialHandler();
    if ((DAT_00C35034 & 1) == 0) {
        DAT_00C35034 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ConsumeTutorialMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&ConsumeTutorialMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00693950
void TutorialControl::RegisterMessageHandlers()
{
    TutorialControl* self = (TutorialControl*)MessageRegistry::Get();
    self->RegisterHandler_ConsumeTutorialMessage();
}

// FUNCTION: 0x00694180
SmartData::SmartObject* TutorialControl::Clone()
{
    return (SmartData::SmartObject*)(new TutorialControl(*this));
}
