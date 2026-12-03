// FLAGS: /O2 /Ob1 /Oy /GS /EHs /Gy /GF /MT /GR
#include "GUI/GUICharGen.h"
#pragma warning(disable : 4716)
#include "GUI/GUIPaperdoll.h"
#include "GUI/AppearanceSlider.h"
#include "GUI/AppearanceSliderGroup.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "C2DASource.h"
#include "CAppearance.h"
#include "CRules.h"
#include "GdaStore.h"
#include "Graphics/IBaseObject.h"
#include "Messages/MessageFactoryRegistry.h"
#include "PortraitProperties.h"
#include "SmartData/TokenStringNotifier.h"
#include "GameModeController.h"
#include "GameModeCharGen.h"
#include "IGUISystem.h"
#include "SaveGame.h"
#include "ECFileAccess/Aliases.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringObserver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/GameMessage.h"
#include "CharGenStartMessage.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUpdateBeardMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"
#include "CharGenResetCreatureMessage.h"
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
#include "CCPlayer.h"
#include "SaveLoadProxy.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"

#include "SmartData/CustomPolicyHelpers/MemberGetterFunctor.h"
#include "SmartData/CustomPolicyHelpers/MemberSetterFunctor.h"
#include "TlkString.h"
#include <intrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

inline GUI::IPaperdollLister::~IPaperdollLister()
{
}

extern CRules *g_rules;

Messages::ClassInfo GUI::GUICharGen::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <class H, class C, class M> __forceinline H *ConstructHandler(void *mem, bool (C::*callback)(const M &))
{
    H *h = new (mem) H;
    reinterpret_cast<bool (C::*&)(const M &)>(h->handlerFn) = callback;
    return h;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenStartHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectGenderMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenGenderHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectRaceMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenRaceHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectClassMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenClassHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectSpecializationMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenSpecHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectBackgroundMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenBgHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectNameMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenNameHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUpdateBeardMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenBeardHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenUploadInfoMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenUploadHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSaveInfoMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenSaveHandler;
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenResetCreatureMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenResetHandler;

template <> inline CharGenStartHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenStartMessage;
}
template <> inline CharGenGenderHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage;
}
template <> inline CharGenRaceHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage;
}
template <> inline CharGenClassHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage;
}
template <> inline CharGenSpecHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectSpecializationMessage;
}
template <> inline CharGenBgHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage;
}
template <> inline CharGenNameHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage;
}
template <> inline CharGenBeardHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(const Messages::CharGenUpdateBeardMessage &msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage;
}
template <> inline CharGenUploadHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(void *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage;
}
template <> inline CharGenSaveHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(void *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage;
}
template <> inline CharGenResetHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(void *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage;
}

namespace GUI
{
bool HasSavedPlayerMorph();
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, SmartData::SmartObject *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(hash, object);
    tm->tokens.SetMemberName((void *)&name, hash);
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

__forceinline void CharGenBeardCall(GUI::AppearanceSliderGroup **g, int arg)
{
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        *sub = &(*g)->sub;
    sub->Set(arg != 0);
    sub->NotifyObservers();
}

namespace Online
{
void __cdecl UploadCharacterInfo(bool silent);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenSelectAppearanceAndSoundSetMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenAppearanceAndSoundHandler;

template <> inline CharGenAppearanceAndSoundHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, UpdateHeroAppearanceMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    UpdateHeroAppearanceHandler;

template <> inline UpdateHeroAppearanceHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, ImportHeroMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    ImportHeroHandler;

template <> inline ImportHeroHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(const ImportHeroMessage &msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_ImportHeroMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen, CharGenStartAppearanceSceneMessage,
                                                        &GUI::GUICharGen::HandleMessage>
    CharGenStartAppearanceHandler;

template <> inline CharGenStartAppearanceHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGen::*Callback)(int *msg);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage;
}

// From
// src/GUI/0x00734390_GUI_GUICharGen_HandleMessage_CharGenUploadInfoMessage.cpp
// FUNCTION: 0x00734390
bool GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage(void *msg)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->UpdateCharacterPortrait();
        Online::UploadCharacterInfo(false);
        return true;
    }
    return false;
}

// From src/GUI/0x007343C0_GUI_GUICharGen_UpdatePaperdoll.cpp
// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->Update(dt);
    }
}

// FUNCTION: 0x00734560
GUI::GUICharGen::SliderEntry::SliderEntry(const SliderEntry &src)
    : sliderId(src.sliderId), label(src.label), setter(src.setter), getter(src.getter), isInteger(src.isInteger),
      rangeMin(src.rangeMin), rangeMax(src.rangeMax)
{
}

// FUNCTION: 0x007345D0
GUI::GUICharGen::SliderEntry &GUI::GUICharGen::SliderEntry::operator=(const SliderEntry &src)
{
    sliderId = src.sliderId;
    src.label.CopyTo(&label);
    setter = src.setter;
    getter = src.getter;
    isInteger = src.isInteger;
    rangeMin = src.rangeMin;
    rangeMax = src.rangeMax;
    return *this;
}

// From src/GUI/0x007354D0_GUI_GUICharGen_OnShow.cpp
// FUNCTION: 0x007354D0
void GUI::GUICharGen::OnShow()
{
    if (paperdoll110 != 0)
    {
        delete paperdoll110;
        paperdoll110 = 0;
    }
    paperdoll110 = new GUIPaperdoll(-1, -1);
    paperdoll110->RegisterTokens();
    paperdoll110->RegisterClass();
    paperdoll110->lister2d0 = (IPaperdollLister *)this;
    GUIScene::OnShow();
    paperdoll110->SetMode(1);
    CCCreature *c = g_clientExoApp->GetCreatureById(field0xC0);
    if (c != 0)
    {
        c->ReleasePortrait();
        c->modelBuildAllowed = false;
        paperdoll110->SetCreature(c, true, true, 0);
    }
}

// From src/GUI/0x007355D0_GUI_GUICharGen_Close.cpp
// FUNCTION: 0x007355D0
void GUI::GUICharGen::Close()
{
    GUIScene::Close();
    if (beardSliderObserver != 0)
    {
        beardSliderObserver->StopObservingAll();
        if (beardSliderObserver != 0)
        {
            delete beardSliderObserver;
        }
        beardSliderObserver = 0;
    }
    if (paperdoll110 != 0)
    {
        paperdoll110->ShutdownInstance();
        paperdoll110->BindToMovie(0);
        paperdoll110->UnregisterToken();
        if (paperdoll110 != 0)
        {
            delete paperdoll110;
        }
        paperdoll110 = 0;
    }
    ClearToken(L"CharGenCreature");
    CCCreature *c = g_clientExoApp->GetCreatureById(field0xC0);
    if (c != 0)
    {
        c->UpdatePortrait();
    }
}

// From src/GUI/0x007356F0_GUI_GUICharGen_RebuildPaperCreature.cpp
// FUNCTION: 0x007356F0
void GUI::GUICharGen::RebuildPaperCreature(int arg)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(field0xC0);
    if (paperdoll110 != 0 && creature != 0)
    {
        if (!reinterpret_cast<bool(__fastcall *)(GUIPaperdoll *)>(&HasSavedPlayerMorph)(paperdoll110))
        {
            creature->modelBuildAllowed = false;
            paperdoll110->SetCreature(creature, true, true, arg);
        }
    }
}

// From src/GUI/0x00736680_GUI_GUICharGen_HandleMessage_CharGenStartMessage.cpp
// FUNCTION: 0x00736680
bool GUI::GUICharGen::HandleMessage_CharGenStartMessage(int *msg)
{
    if (paperdoll110 != 0)
    {
        paperdoll110->RefreshSourceCreature();
    }
    unsigned int attr = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        attr = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = attr;
    ev->SetObject(0, msg[1]);
    ev->type = 0x2c;
    ev->SetInteger(0, msg[2]);
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    return true;
}

// From
// src/GUI/0x00736760_GUI_GUICharGen_HandleMessage_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x00736760
bool GUI::GUICharGen::HandleMessage_CharGenSelectGenderMessage(int *msg)
{
    const CharGenSelectGenderMessage &message = *reinterpret_cast<const CharGenSelectGenderMessage *>(msg);
    unsigned int value = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        value = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = value;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x36;
    ev->SetInteger(0, message.genderId);
    g_clientExoApp->aiMaster->DeliverNow(value, value, 10, ev);
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(0);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736860_GUI_GUICharGen_HandleMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00736860
bool GUI::GUICharGen::HandleMessage_CharGenSelectRaceMessage(int *msg)
{
    const CharGenSelectRaceMessage &message = *reinterpret_cast<const CharGenSelectRaceMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        creator = module->CGameObject_data.Get();
    }
    if (message.previousRaceId != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2e;
        ev->SetInteger(0, message.previousRaceId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.raceId != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2e;
        ev->SetInteger(0, message.raceId);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(1);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x007369F0_GUI_GUICharGen_HandleMessage_CharGenSelectClassMessage.cpp
// FUNCTION: 0x007369F0
bool GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage(int *msg)
{
    const CharGenSelectClassMessage &message = *reinterpret_cast<const CharGenSelectClassMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.previousClassId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x2f;
        ev->SetInteger(0, message.previousClassId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.classId != 0)
    {
        CScriptEvent *ev2 = new CScriptEvent();
        ev2->creator = creator;
        ev2->SetObject(0, message.creatureId);
        ev2->type = 0x2f;
        ev2->SetInteger(0, message.classId);
        ev2->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev2);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(2);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736B80_GUI_GUICharGen_HandleMessage_CharGenSelectSpecializationMessage.cpp
// FUNCTION: 0x00736B80
bool GUI::GUICharGen::HandleMessage_CharGenSelectSpecializationMessage(int *msg)
{
    const CharGenSelectSpecializationMessage &message =
        *reinterpret_cast<const CharGenSelectSpecializationMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.specializationId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x34;
        ev->SetInteger(0, message.specializationId);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(4);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736C80_GUI_GUICharGen_HandleMessage_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00736C80
bool GUI::GUICharGen::HandleMessage_CharGenSelectBackgroundMessage(int *msg)
{
    const CharGenSelectBackgroundMessage &message = *reinterpret_cast<const CharGenSelectBackgroundMessage *>(msg);
    unsigned int creator = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        creator = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = 0;
    if (message.previousBackgroundId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x37;
        ev->SetInteger(0, message.previousBackgroundId);
        ev->SetInteger(1, 0);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.backgroundId != 0)
    {
        ev = new CScriptEvent();
        ev->creator = creator;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x37;
        ev->SetInteger(0, message.backgroundId);
        ev->SetInteger(1, 1);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, ev);
    }
    if (message.rebuildPaperdoll != 0)
    {
        RebuildPaperCreature(3);
        if (paperdoll110 != 0)
        {
            paperdoll110->LoadHeadPreset(0.0f, true, false);
        }
    }
    return true;
}

// From
// src/GUI/0x00736E10_GUI_GUICharGen_HandleMessage_CharGenSelectAppearanceAndSoundSetMessage.cpp
// FUNCTION: 0x00736E10
bool GUI::GUICharGen::HandleMessage_CharGenSelectAppearanceAndSoundSetMessage(int *msg)
{
    const CharGenSelectAppearanceAndSoundSetMessage &message =
        *reinterpret_cast<const CharGenSelectAppearanceAndSoundSetMessage *>(msg);
    unsigned int attr = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        attr = m->CGameObject_data.Get();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = attr;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x30;
    ev->SetString(0, reinterpret_cast<const ECBase::ECString *>(&message.name));
    g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
    if (paperdoll110 != 0)
    {
        paperdoll110->SavePortraitSettingsToPlayerChar();
        paperdoll110->CommitHeadMorph();
    }
    return true;
}

// From
// src/GUI/0x00736F00_GUI_GUICharGen_HandleMessage_CharGenSelectNameMessage.cpp
// FUNCTION: 0x00736F00
bool GUI::GUICharGen::HandleMessage_CharGenSelectNameMessage(int *msg)
{
    const CharGenSelectNameMessage &message = *reinterpret_cast<const CharGenSelectNameMessage *>(msg);
    unsigned int pvVar4 = (unsigned int)-1;
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        pvVar4 = m->CGameObject_data.Get();
    }
    ECBase::ECString *playerName = attrE8.GetValueAddress();
    if (playerName->empty())
    {
        *attrE8.GetValueAddress() = "Hero";
        attrE8.NotifyObservers();
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->creator = pvVar4;
    ev->SetObject(0, message.creatureId);
    ev->type = 0x31;
    ev->SetString(0, attrE8.GetValueAddress());
    g_clientExoApp->aiMaster->DeliverNow(pvVar4, pvVar4, 10, ev);
    CClientExoApp *app = g_clientExoApp;
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    app->GetParty()->SetHero(creature);
    return true;
}

// From
// src/GUI/0x00737050_GUI_GUICharGen_HandleMessage_CharGenUpdateBeardMessage.cpp
// FUNCTION: 0x00737050
bool GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage &msg)
{
    int idx = beardSliderIndex;
    if (idx >= 0)
    {
        ECBase::ECDynArray<AppearanceSlider<float> *> *h = attr134.GetValueAddress();
        AppearanceSlider<float> **p = h->GetOrDefault(idx);
        float v = (*p)->attr9c.Get();
        if (v > 1e-6f)
        {
            ECBase::ECDynArray<AppearanceSliderGroup *> *h2 = attr118.GetValueAddress();
            GUI::AppearanceSliderGroup **g;
            g = h2->GetOrDefault(5);
            SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification> *sub = &(*g)->sub;
            sub->Set(false);
            sub->NotifyObservers();
            g = h2->GetOrDefault(6);
            CharGenBeardCall(g, 0);
            return true;
        }
    }
    ECBase::ECDynArray<AppearanceSliderGroup *> *h3 = attr118.GetValueAddress();
    GUI::AppearanceSliderGroup **g3;
    g3 = h3->GetOrDefault(5);
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        *sub = &(*g3)->sub;
    sub->Set(true);
    sub->NotifyObservers();
    g3 = h3->GetOrDefault(6);
    CharGenBeardCall(g3, 1);
    return true;
}

// From
// src/GUI/0x007371C0_GUI_GUICharGen_HandleMessage_CharGenSaveInfoMessage.cpp
// FUNCTION: 0x007371C0
bool GUI::GUICharGen::HandleMessage_CharGenSaveInfoMessage(void *msg)
{
    GameModeCharGen *charGen = (GameModeCharGen *)g_clientExoApp->GetGameModeController()->modes[11];
    if (charGen)
    {
        g_clientExoApp->GetGUISystem()->ShowScene(0x24);
        SaveGame *save = g_clientExoApp->saveGame;
        if (save && save->CreateCharacterFolder())
        {
            charGen->RefreshPaperdoll();
        }
        CCCreature *hero = GetHeroCreature(g_clientExoApp);
        ECBase::ECString heroName =
            hero ? *hero->nameAttribute.GetValueAddress()->GetText() : ECBase::ECString(L"Hero");
        ECBase::ECString folder = FindAlias(L"PLAYERS").c_str() + save->characterFolderName;
        paperdoll110->WriteCharFile(folder + "\\" + heroName + L".chr");
        g_clientExoApp->GetGUISystem()->CloseScene(0x24);
    }
    return true;
}

// From
// src/GUI/0x00737910_GUI_GUICharGen_RegisterHandler_CharGenStartMessage.cpp
// FUNCTION: 0x00737910
void GUI::GUICharGen::RegisterHandler_CharGenStartMessage()
{
    CharGenStartHandler *h = new CharGenStartHandler;
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUICharGen::s_classInfo, (unsigned int *)&CharGenStartMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x007379C0_GUI_GUICharGen_RegisterHandler_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x007379C0
void GUI::GUICharGen::RegisterHandler_CharGenSelectGenderMessage()
{
    CharGenGenderHandler *h = new CharGenGenderHandler;
    if (!(CharGenSelectGenderMessage::GetType::s_guard & 1))
    {
        CharGenSelectGenderMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectGenderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUICharGen::s_classInfo, (unsigned int *)&CharGenSelectGenderMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x00737A70_GUI_GUICharGen_RegisterHandler_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00737A70
void GUI::GUICharGen::RegisterHandler_CharGenSelectRaceMessage()
{
    CharGenRaceHandler *h = new CharGenRaceHandler;
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectRaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectRaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUICharGen::s_classInfo, (unsigned int *)&CharGenSelectRaceMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x00737B20_GUI_GUICharGen_RegisterHandler_CharGenSelectClassMessage.cpp
// FUNCTION: 0x00737B20
void GUI::GUICharGen::RegisterHandler_CharGenSelectClassMessage()
{
    CharGenClassHandler *h = new CharGenClassHandler;
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectClassMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register(reinterpret_cast<unsigned int *>(&GUICharGen::s_classInfo),
                   reinterpret_cast<unsigned int *>(&CharGenSelectClassMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00737BD0_GUI_GUICharGen_RegisterHandler_CharGenSelectSpecializationMessage.cpp
// FUNCTION: 0x00737BD0
void GUI::GUICharGen::RegisterHandler_CharGenSelectSpecializationMessage()
{
    CharGenSpecHandler *h = new CharGenSpecHandler;
    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectSpecializationMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectSpecializationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register(reinterpret_cast<unsigned int *>(&GUICharGen::s_classInfo),
                   reinterpret_cast<unsigned int *>(&CharGenSelectSpecializationMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00737C80_GUI_GUICharGen_RegisterHandler_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00737C80
void GUI::GUICharGen::RegisterHandler_CharGenSelectBackgroundMessage()
{
    CharGenBgHandler *h = new CharGenBgHandler;
    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectBackgroundMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectBackgroundMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&GUICharGen::s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenSelectBackgroundMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00737D30_GUI_GUICharGen_RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage.cpp
// FUNCTION: 0x00737D30
void GUI::GUICharGen::RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage()
{
    CharGenAppearanceAndSoundHandler *h = new CharGenAppearanceAndSoundHandler;
    if ((CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectAppearanceAndSoundSetMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectAppearanceAndSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenSelectAppearanceAndSoundSetMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00737DE0_GUI_GUICharGen_RegisterHandler_CharGenSelectNameMessage.cpp
// FUNCTION: 0x00737DE0
void GUI::GUICharGen::RegisterHandler_CharGenSelectNameMessage()
{
    CharGenNameHandler *h = new CharGenNameHandler;
    if (!(CharGenSelectNameMessage::GetType::s_guard & 1))
    {
        CharGenSelectNameMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectNameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUI::GUICharGen::s_classInfo,
                   (unsigned int *)&CharGenSelectNameMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x00737E90_GUI_GUICharGen_RegisterHandler_CharGenUpdateBeardMessage.cpp
// FUNCTION: 0x00737E90
void GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage()
{
    CharGenBeardHandler *h = new CharGenBeardHandler;
    if (!(CharGenUpdateBeardMessage::GetType::s_guard & 1))
    {
        CharGenUpdateBeardMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUpdateBeardMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUI::GUICharGen::s_classInfo,
                   (unsigned int *)&CharGenUpdateBeardMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x00737F40_GUI_GUICharGen_RegisterHandler_CharGenUploadInfoMessage.cpp
// FUNCTION: 0x00737F40
void GUI::GUICharGen::RegisterHandler_CharGenUploadInfoMessage()
{
    CharGenUploadHandler *h = new CharGenUploadHandler;
    if ((CharGenUploadInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUploadInfoMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUploadInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register(reinterpret_cast<unsigned int *>(&GUI::GUICharGen::s_classInfo),
                   reinterpret_cast<unsigned int *>(&CharGenUploadInfoMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00737FF0_GUI_GUICharGen_RegisterHandler_CharGenSaveInfoMessage.cpp
// FUNCTION: 0x00737FF0
void GUI::GUICharGen::RegisterHandler_CharGenSaveInfoMessage()
{
    CharGenSaveHandler *h = new CharGenSaveHandler;
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSaveInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)&GUICharGen::s_classInfo, (unsigned int *)&CharGenSaveInfoMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x00738410_GUI_GUICharGen_HandleMessage_CharGenResetCreatureMessage.cpp
// FUNCTION: 0x00738410
bool GUI::GUICharGen::HandleMessage_CharGenResetCreatureMessage(void *msg)
{
    ClearToken(L"CharGenCreature");
    SmartData::SmartObject *object = 0;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        player->ResetForCharGen();
    }
    CCParty *party = player->party;
    CClientExoApp *app = g_clientExoApp;
    unsigned int id = party->GetHero();
    CCCreature *hero = app->GetCreatureById(id);
    field0xC0 = hero->CGameObject_data.Get();
    paperdoll110->Refresh(hero, true, true);
    if (hero != 0)
    {
        object = hero;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}

// From
// src/GUI/0x00738550_GUI_GUICharGen_HandleMessage_UpdateHeroAppearanceMessage.cpp
// FUNCTION: 0x00738550
bool GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage(int *msg)
{
    ClearToken(L"CharGenCreature");
    SaveLoadProxy *slp = g_clientExoApp->saveLoadProxy;
    const UpdateHeroAppearanceMessage &message = *reinterpret_cast<const UpdateHeroAppearanceMessage *>(msg);
    if (!slp->ImportHeroFromSave(message.heroIndex, message.saveIndex, true, message.refreshSaveList == 1))
    {
        return false;
    }
    CClientExoApp *app = g_clientExoApp;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *hero = app->GetCreatureById(party->GetHero());
    paperdoll110->Refresh(hero, false, true);
    SmartData::SmartObject *object = 0;
    if (hero != 0)
    {
        object = hero;
    }
    RegisterTokenObject(L"CharGenCreature", object);
    return true;
}

// From src/GUI/0x007386B0_GUI_GUICharGen_HandleMessage_ImportHeroMessage.cpp
// FUNCTION: 0x007386B0
bool GUI::GUICharGen::HandleMessage_ImportHeroMessage(const ImportHeroMessage &msg)
{
    {
        ECBase::ECString key(L"CharGenCreature");
        SmartData::TokenManager *manager = SmartData::TokenManager::Get();
        manager->ClearObject(manager->tokens.GetMemberId((void *)&key));
    }
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    if (!proxy->ImportHeroFromSave(msg.heroIndex, msg.saveIndex, false, true))
    {
        return false;
    }

    CClientExoApp *app = g_clientExoApp;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *hero = app->GetCreatureById(party->GetHero());
    if (!hero)
    {
        return false;
    }
    if (paperdoll110)
    {
        paperdoll110->Refresh(hero, false, true);
    }
    {
        ECBase::ECString key(L"CharGenCreature");
        SmartData::TokenManager::Get()->RegisterToken(key, hero);
    }
    if (EclipseGame::Get())
    {
        ECBase::ECString name(*hero->nameAttribute.GetValueAddress()->GetText());
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'PIMP', &name, 0);
    }
    if (g_clientExoApp->gameModeController->GetGameMode() == 11)
    {
        hero->modelBuildAllowed = true;
    }
    return true;
}

__forceinline unsigned int SliderArraySize(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *arr)
{
    // Keep the loop's count distinct from the checked vector subscript below.
    typedef GUI::AppearanceSlider<float> **Position;
    struct Range
    {
        Position first;
        Position last;
    };
    const Position *__restrict first = &arr->RawFirstRef();
    const Position *__restrict last = &arr->RawLastRef();
    Range range;
    range.first = *first;
    if (!range.first)
    {
        return 0;
    }
    range.last = *last;
    return static_cast<unsigned int>(range.last - range.first);
}

__forceinline GUI::AppearanceSlider<float> **SliderAt(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *arr,
                                                      unsigned i)
{
    if (i < arr->size())
    {
        return &arr->ElementAt(i);
    }
    return &ECBase::ECDynArray<GUI::AppearanceSlider<float> *>::s_default;
}

__forceinline void RefreshSliderAttr(SmartData::IAttribute *a)
{
    a->NotifyObservers();
}

// From src/GUI/0x00738860_GUI_GUICharGen_OnPaperdollChanged.cpp
// FUNCTION: 0x00738860 GUI::GUICharGen::_purecall
void GUI::GUICharGen::_purecall()
{
    unsigned i = 0;
    ECBase::ECDynArray<AppearanceSlider<float> *> *arr = attr134.GetValueAddress();
    for (; i < SliderArraySize(arr); ++i)
    {
        RefreshSliderAttr(&(*SliderAt(arr, i))->attr9c);
    }
}

// From
// src/GUI/0x007388C0_GUI_GUICharGen_RegisterHandler_CharGenResetCreatureMessage.cpp
// FUNCTION: 0x007388C0
void GUI::GUICharGen::RegisterHandler_CharGenResetCreatureMessage()
{
    CharGenResetHandler *h = new CharGenResetHandler;
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenResetCreatureMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    ((MessageRegistry *)this)
        ->Register(reinterpret_cast<unsigned int *>(&GUICharGen::s_classInfo),
                   reinterpret_cast<unsigned int *>(&CharGenResetCreatureMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00738970_GUI_GUICharGen_RegisterHandler_UpdateHeroAppearanceMessage.cpp
// FUNCTION: 0x00738970
void GUI::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    UpdateHeroAppearanceHandler *h = new UpdateHeroAppearanceHandler;
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&UpdateHeroAppearanceMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00738A20_GUI_GUICharGen_RegisterHandler_ImportHeroMessage.cpp
// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    ImportHeroHandler *h = new ImportHeroHandler;
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&ImportHeroMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x00739730_GUI_GUICharGen_GUICharGen.cpp
// FUNCTION: 0x00739730
GUI::GUICharGen::~GUICharGen()
{
    if (paperdoll110 != 0)
    {
        paperdoll110->UnregisterToken();
        delete paperdoll110;
    }
    if (beardSliderObserver != 0)
    {
        delete beardSliderObserver;
    }
    attr134.GetValueAddress()->DestroyAll(0);
}

// From src/GUI/0x00739890_GUI_GUICharGen_GetClassInfo.cpp
// FUNCTION: 0x00739890
Messages::ClassInfo *GUI::GUICharGen::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x007399D0_GUI_GUICharGen_GUICharGen.cpp
// FUNCTION: 0x007399D0
GUI::GUICharGen::GUICharGen(const GUICharGen &other)
    : GUICharGenBase(other), IPaperdollLister(), attrC8(other.attrC8), attrD8(other.attrD8), attrE8(other.attrE8),
      paperdoll110(other.paperdoll110), beardSliderIndex(other.beardSliderIndex), attr118(other.attr118),
      attr134(other.attr134), beardSliderObserver(other.beardSliderObserver)
{
}

typedef GUI::GUIPaperdoll::SliderEntry AppearanceSliderEntry;
// Keep the VC8 resize implementation's inlined count with size() out of line for the slider search.
template <>
inline __declspec(noinline) void std::vector<AppearanceSliderEntry>::resize(size_type count,
                                                                            AppearanceSliderEntry value)
{
    if ((_Myfirst == 0 ? 0 : _Mylast - _Myfirst) < count)
        _Insert_n(end(), count - (_Myfirst == 0 ? 0 : _Mylast - _Myfirst), value);
    else if (count < (_Myfirst == 0 ? 0 : _Mylast - _Myfirst))
        erase(begin() + count, end());
}

template <> std::vector<AppearanceSliderEntry>::size_type std::vector<AppearanceSliderEntry>::size() const;
template __declspec(noinline) std::vector<GUI::AppearanceSlider<float> *>::iterator std::vector<
    GUI::AppearanceSlider<float> *>::insert(iterator, GUI::AppearanceSlider<float> *const &);

namespace GUI
{
namespace AddAppearanceSlider
{
// The fallback row's LocString is initialized at startup.
GUIPaperdoll::SliderEntry s_defaultSliderEntry;
} // namespace AddAppearanceSlider
} // namespace GUI

typedef ECBase::ECDynArray<GUI::AppearanceSlider<float> *> AppearanceSliders;

// VC8 represents these member pointers as a code pointer and a this adjustment.
struct PaperdollMemberFunction
{
    void *function;
    int adjustment;
};

static __forceinline AppearanceSliders *ConfigureAndAppendSlider(
    SmartData::Attribute<AppearanceSliders, SmartData::IndexedPointerMemberLookup> &sliders,
    GUI::AppearanceSlider<float> *slider, GUI::GUIPaperdoll *paper, void *setFn, int setAdjust,
    const PaperdollMemberFunction &getter)
{
    GUI::AppearanceSlider<float> *value = slider;
    PaperdollMemberFunction temporary;
    temporary.adjustment = setAdjust;
    slider->attr9c.getter = static_cast<SmartData::CustomPolicyHelpers::GetterFunctor<float> *>(
        SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Create(paper, getter.function,
                                                                                              getter.adjustment));
    slider->attr9c.setter = static_cast<SmartData::CustomPolicyHelpers::SetterFunctor<float> *>(
        SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Create(
            paper, setFn, static_cast<const volatile PaperdollMemberFunction &>(temporary).adjustment));

    AppearanceSliders *arr = sliders.GetValueAddress();
    if (arr->InlineSize() < arr->capacity())
    {
        GUI::AppearanceSlider<float> **end = arr->RawLast();
        *end = slider;
        arr->RawLastRef() = end + 1;
    }
    else
    {
        GUI::AppearanceSlider<float> **where = arr->RawLast();
        if (arr->RawFirst() > where)
            _invalid_parameter_noinfo();
        AppearanceSliders::iterator end;
        end._Mycont = arr;
        end._Myptr = where;
        // VC8 passes an explicit return buffer for the iterator. Reuse the setter's
        // storage after both callbacks have been bound.
        typedef std::vector<GUI::AppearanceSlider<float> *> SliderVector;
        typedef char IteratorFitsInSetterStorage[sizeof(SliderVector::iterator) == sizeof(temporary) ? 1 : -1];
        typedef SliderVector::iterator (SliderVector::*Insert)(SliderVector::iterator,
                                                               GUI::AppearanceSlider<float> *const &);
        typedef SliderVector::iterator *(SliderVector::*InsertInto)(void *, SliderVector::iterator,
                                                                    GUI::AppearanceSlider<float> *const &);
        (arr->*reinterpret_cast<InsertInto>(static_cast<Insert>(&SliderVector::insert)))(&temporary, end, value);
    }
    return arr;
}

// FUNCTION: 0x00739B10
void GUI::GUICharGen::AddAppearanceSlider(int sliderId, int group, void *sliderDefs)
{
    unsigned i = 0;
    ECBase::ECDynArray<AppearanceSliderEntry> *defs =
        static_cast<ECBase::ECDynArray<AppearanceSliderEntry> *>(sliderDefs);
    if (i < defs->size())
    {
        unsigned offset = 0;
        do
        {
            AppearanceSliderEntry *entry;
            if (defs->RawFirst() == 0 || i >= defs->InlineSize())
            {
                entry = &GUI::AddAppearanceSlider::s_defaultSliderEntry;
            }
            else
            {
                entry = static_cast<AppearanceSliderEntry *volatile &>(defs->RawFirstRef()) + offset;
            }
            if (entry->id == sliderId)
            {
                AppearanceSliderEntry *selected;
                if (defs->RawFirst() == 0 || i >= defs->InlineSize())
                {
                    selected = &GUI::AddAppearanceSlider::s_defaultSliderEntry;
                }
                else
                {
                    _ReadWriteBarrier();
                    selected = defs->RawFirstRef() + i;
                }
                if (selected == 0)
                    break;
                AppearanceSlider<float> *slider = new AppearanceSlider<float>(
                    group, static_cast<const TlkString *>(&selected->text), (paperdoll110->*selected->getter)(),
                    selected->isInteger, selected->rangeMin, selected->rangeMax);
                const PaperdollMemberFunction &setter =
                    reinterpret_cast<const PaperdollMemberFunction &>(selected->setter);
                AppearanceSliders *arr =
                    ConfigureAndAppendSlider(attr134, slider, paperdoll110, setter.function, setter.adjustment,
                                             reinterpret_cast<const PaperdollMemberFunction &>(selected->getter));
                if (sliderId == 0x2a)
                {
                    int count = arr->InlineSize();
                    beardSliderIndex = count - 1;
                }
                break;
            }
            ++i;
            ++offset;
        } while (i < defs->size());
    }
}

template <>
inline __declspec(noinline) std::vector<AppearanceSliderEntry>::size_type std::vector<AppearanceSliderEntry>::size()
    const
{
    return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
}

// FUNCTION: 0x00739D20
bool GUI::GUICharGen::HandleMessage_CharGenStartAppearanceSceneMessage(int *msg)
{
    const CharGenStartAppearanceSceneMessage &message =
        *reinterpret_cast<const CharGenStartAppearanceSceneMessage *>(msg);
    attr134.GetValueAddress()->DestroyAll(0);
    ECBase::ECDynArray<AppearanceSliderGroup *> *groups = attr118.GetValueAddress();
    AppearanceSliderGroup **slot = &(*groups)[5];
    (*slot)->sub.Set(true);
    slot = &(*groups)[6];
    (*slot)->sub.Set(true);

    GUIPaperdoll *pd = paperdoll110;
    beardSliderIndex = -1;
    if (pd != 0 && pd->paperCreature.Get() != 0)
    {
        if (pd->sourceCreature != 0)
        {
            pd->sourceCreature->modelBuildAllowed = 0;
            Graphics::IBaseObject *model =
                static_cast<Graphics::IBaseObject *>(paperdoll110->sourceCreature->CCObject::GetCurrentModel());
            model->ClearMorph();
            CCCreature *creature = paperdoll110->sourceCreature;
            creature->appearance->ResetHead();
            paperdoll110->ClearPlayerCharMorph();
            if (message.initializeDefaultAppearance == 1)
            {
                if (message.skipDefaultAppearance == 0)
                    paperdoll110->LoadHeadPreset(0.0f, false, false);
                C2DASource *table = g_rules->gdaStore->FindTable(7);
                if (table != 0 && message.skipDefaultAppearance == 0)
                {
                    int row = 1;
                    int rowCount = table->vf14();
                    ECBase::ECString name;
                    for (int i = 0; i < rowCount; ++i)
                    {
                        table->GetStringByRowIndex(i, 0xb49ca166, &name);
                        if (name.EqualsNoCase(ECBase::ECString("default")))
                        {
                            row = i;
                            break;
                        }
                    }
                    float f58 = 0, f64 = 0, f5c = 0, f54 = 0, f68 = 0;
                    int iv70 = 0;
                    float f6c = 0;
                    table->GetFloatByRowIndex(row, 0x5b84aec7, &f58);
                    table->GetFloatByRowIndex(row, 0x97a92b07, &f64);
                    table->GetFloatByRowIndex(row, 0xefbefd6c, &f5c);
                    table->GetFloatByRowIndex(row, 0xdb253899, &f54);
                    table->GetFloatByRowIndex(row, 0x3a4bfc34, &f68);
                    table->GetIntByRowIndex(row, 0xc9210008, &iv70);
                    table->GetFloatByRowIndex(row, 0x39950924, &f6c);
                    CCCreature *obj = paperdoll110->paperCreature.Get();
                    if (obj)
                    {
                        PortraitProperties **data = obj->portraitProperties.GetValueAddress();
                        (*data)->f58 = f58;
                        (*data)->f5c = f64;
                        (*data)->f60 = f5c;
                        (*data)->f64 = f68;
                        (*data)->f68 = f54;
                        (*data)->portraitTint.Set((float)iv70);
                        (*data)->expressionTime = f6c;
                    }
                }
            }
        }
        paperdoll110->UpdateCharGenScreenshot();
        paperdoll110->paperCreature.Get()->SetIsPlayerCharacter(1);
        paperdoll110->paperCreature.Get()->UpdatePortrait();
        ECBase::ECDynArray<GUIPaperdoll::SliderEntry> entries(0);
        paperdoll110->BuildSliderEntries(&entries);
        AddAppearanceSlider(40, 0, &entries);
        AddAppearanceSlider(44, 1, &entries);
        AddAppearanceSlider(45, 1, &entries);
        AddAppearanceSlider(46, 1, &entries);
        AddAppearanceSlider(47, 1, &entries);
        AddAppearanceSlider(48, 1, &entries);
        AddAppearanceSlider(49, 1, &entries);
        AddAppearanceSlider(8, 1, &entries);
        AddAppearanceSlider(9, 1, &entries);
        AddAppearanceSlider(34, 1, &entries);
        AddAppearanceSlider(35, 1, &entries);
        AddAppearanceSlider(36, 1, &entries);
        AddAppearanceSlider(41, 2, &entries);
        AddAppearanceSlider(42, 2, &entries);
        AddAppearanceSlider(43, 2, &entries);
        AddAppearanceSlider(37, 2, &entries);
        AddAppearanceSlider(38, 2, &entries);
        AddAppearanceSlider(39, 2, &entries);
        AddAppearanceSlider(10, 3, &entries);
        AddAppearanceSlider(6, 3, &entries);
        AddAppearanceSlider(4, 3, &entries);
        AddAppearanceSlider(5, 3, &entries);
        AddAppearanceSlider(7, 3, &entries);
        AddAppearanceSlider(16, 3, &entries);
        AddAppearanceSlider(17, 3, &entries);
        AddAppearanceSlider(30, 4, &entries);
        AddAppearanceSlider(27, 4, &entries);
        AddAppearanceSlider(25, 4, &entries);
        AddAppearanceSlider(24, 4, &entries);
        AddAppearanceSlider(29, 4, &entries);
        AddAppearanceSlider(22, 4, &entries);
        AddAppearanceSlider(23, 4, &entries);
        AddAppearanceSlider(26, 4, &entries);
        AddAppearanceSlider(28, 4, &entries);
        AddAppearanceSlider(0, 5, &entries);
        AddAppearanceSlider(1, 5, &entries);
        AddAppearanceSlider(2, 5, &entries);
        AddAppearanceSlider(3, 5, &entries);
        AddAppearanceSlider(11, 6, &entries);
        AddAppearanceSlider(15, 6, &entries);
        AddAppearanceSlider(12, 6, &entries);
        AddAppearanceSlider(13, 6, &entries);
        AddAppearanceSlider(14, 6, &entries);
        AddAppearanceSlider(18, 6, &entries);
        AddAppearanceSlider(19, 6, &entries);
        AddAppearanceSlider(20, 6, &entries);
        AddAppearanceSlider(21, 6, &entries);
        AddAppearanceSlider(31, 7, &entries);
        AddAppearanceSlider(32, 7, &entries);
        AddAppearanceSlider(33, 7, &entries);
        AddAppearanceSlider(50, 8, &entries);
        AddAppearanceSlider(51, 8, &entries);
        AddAppearanceSlider(52, 8, &entries);
        AddAppearanceSlider(53, 8, &entries);
        AddAppearanceSlider(54, 8, &entries);
        AddAppearanceSlider(55, 8, &entries);
        AddAppearanceSlider(56, 8, &entries);
        AddAppearanceSlider(57, 8, &entries);
        if (!beardSliderObserver && beardSliderIndex >= 0)
        {
            ECBase::ECString path(L"GUICharGen.AppearanceSliders.");
            path.append(static_cast<long>(beardSliderIndex));
            path.append(L".Value");
            beardSliderObserver = new SmartData::TokenStringNotifier(&path, new CharGenUpdateBeardMessage, this);
            beardSliderObserver->Refresh();
        }
    }
    return true;
}

// From
// src/GUI/0x0073A560_GUI_GUICharGen_RegisterHandler_CharGenStartAppearanceSceneMessage.cpp
// FUNCTION: 0x0073A560
void GUI::GUICharGen::RegisterHandler_CharGenStartAppearanceSceneMessage()
{
    CharGenStartAppearanceHandler *h = new CharGenStartAppearanceHandler;
    if ((CharGenStartAppearanceSceneMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartAppearanceSceneMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenStartAppearanceSceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenStartAppearanceSceneMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0073A610_GUI_GUICharGen_Clone.cpp
// FUNCTION: 0x0073A610
SmartData::SmartObject *GUI::GUICharGen::Clone()
{
    return new GUICharGen(*this);
}

// From src/GUI/0x0073B140_GUI_GUICharGen_RegisterMessageHandlers.cpp
// FUNCTION: 0x0073B140
void GUI::GUICharGen::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUICharGen *self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenResetCreatureMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectGenderMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectRaceMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectClassMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectSpecializationMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectBackgroundMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenStartAppearanceSceneMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectAppearanceAndSoundSetMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSelectNameMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_UpdateHeroAppearanceMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_ImportHeroMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenUpdateBeardMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenUploadInfoMessage();
    self = (GUICharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenSaveInfoMessage();
}

// From src/GUI/0x0073B400_GUI_GUICharGen_RegisterClass.cpp
// FUNCTION: 0x0073B400
int GUI::GUICharGen::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        GUICharGenBase::RegisterClass();
        GUICharGen::RegisterMessageHandlers();
    }
} // HACK(0x0073B400): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

template <> inline __declspec(noinline) ECBase::ECDynArray<GUI::AppearanceSliderGroup *>::~ECDynArray()
{
}
template <> inline __declspec(noinline) ECBase::ECDynArray<GUI::AppearanceSlider<float> *>::~ECDynArray()
{
}

template <>
__declspec(noinline) ECBase::ECDynArray<GUI::AppearanceSliderGroup *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}

static __forceinline void AppendSliderGroup(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> &groups,
                                            GUI::AppearanceSliderGroup *group)
{
    groups.push_back(group);
}

template <class T> static __forceinline void RegisterCharGenText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

static __forceinline const ECBase::ECString &CharGenSceneName(const ECBase::ECString &name)
{
    return name;
}

static __forceinline const LocString *SliderGroupName(const LocString &name)
{
    return &name;
}

// FUNCTION: 0x0073B460
GUI::GUICharGen::GUICharGen()
    : GUICharGenBase(CharGenSceneName(L"CharGen"), 0), attrC8(false), attrD8(false), attrE8(ECBase::ECString()),
      paperdoll110(0), beardSliderIndex(-1), attr118(ECBase::ECDynArray<AppearanceSliderGroup *>(0)),
      attr134(ECBase::ECDynArray<AppearanceSlider<float> *>(0)), beardSliderObserver(0)
{
    RegisterTokenObject(L"GUICharGen", this);
    AddNamedMember(L"ImportEnabled", &attrC8);
    AddNamedMember(L"CharCreatorRunning", &attrD8);
    AddNamedMember(L"AppearanceSliderGroups", &attr118);
    AddNamedMember(L"AppearanceSliders", &attr134);
    AddNamedMember(L"TempCharName", &attrE8);
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7a3)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7a4)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7b0)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7b8)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7c1)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7cb)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7d0)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7da)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7de)))));
    AppendSliderGroup(*attr118.GetValueAddress(),
                      new AppearanceSliderGroup(const_cast<LocString *>(SliderGroupName(LocString(0x5b7e6)))));

    RegisterCharGenText<CharGenResetCreatureMessage>(L"CharGenResetCreatureMessage");
    RegisterCharGenText<CharGenSelectGenderMessage>(L"CharGenSelectGenderMessage");
    RegisterCharGenText<CharGenSelectRaceMessage>(L"CharGenSelectRaceMessage");
    RegisterCharGenText<CharGenSelectClassMessage>(L"CharGenSelectClassMessage");
    RegisterCharGenText<CharGenSelectSpecializationMessage>(L"CharGenSelectSpecializationMessage");
    RegisterCharGenText<CharGenSelectBackgroundMessage>(L"CharGenSelectBackgroundMessage");
    RegisterCharGenText<CharGenStartAppearanceSceneMessage>(L"CharGenStartAppearanceSceneMessage");
    RegisterCharGenText<CharGenSelectAppearanceAndSoundSetMessage>(L"CharGenSelectAppearanceAndSoundSetMessage");
    RegisterCharGenText<CharGenSelectNameMessage>(L"CharGenSelectNameMessage");
    RegisterCharGenText<CharGenUpdateBeardMessage>(L"CharGenUpdateBeardMessage");
    RegisterCharGenText<CharGenUploadInfoMessage>(L"CharGenUploadInfoMessage");
    RegisterCharGenText<CharGenSaveInfoMessage>(L"CharGenSaveInfoMessage");
}
