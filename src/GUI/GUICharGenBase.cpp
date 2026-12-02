// The original translation unit of the object 0x007FCA90..0x007FDB40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUICharGenBase.h"
#include "AIMaster.h"
#include "AutoLevelUpMessage.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CharGenAssignAbilityMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenStartMessage.h"
#include "LoadSeededCharactersMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ResetMessage.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"

template <> void MessageFactoryRegistry::RegisterText<CharGenStartMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<ResetMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<CharGenEndMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<CharGenAssignAttributeMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<CharGenAssignAbilityMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<AutoLevelUpMessage>(const ECBase::ECString &);

template <> void MessageFactoryRegistry::RegisterText<LoadSeededCharactersMessage>(const ECBase::ECString &);

template <>
void MessageFactoryRegistry::RegisterText<UpdatePaperDollFromSeededCharacterMessage>(const ECBase::ECString &);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, ResetMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    ResetHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenEndMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    CharGenEndHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAbilityMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    AbilityHandler;

template <> inline ResetHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ResetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage;
}

template <> inline CharGenEndHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const CharGenEndMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage;
}

template <> inline AbilityHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const CharGenAssignAbilityMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage;
}

template <class MessageType, class Guard> static __forceinline void LinkGameMessageClass(Guard &guard)
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MessageType::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

namespace GUI
{
// The inherited declaration returns int, but this override leaves EAX
// unspecified.
#pragma warning(push)
#pragma warning(disable : 4716)

} // namespace GUI

#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Private/MessageHandler.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/MessageReceiver.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, AutoLevelUpMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ::AutoLevelUpMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage;
}

#include "GUI/GUICharGen.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "GameModeController.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "SaveGame.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

}

static __forceinline void SendTelemetry()
{
    ECBase::ECString zero("0");
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4c415554, &zero, 0);
}

static __forceinline void ClearCreature(const ECBase::ECString &name)
{
    SmartData::TokenManager *tokens = SmartData::TokenManager::Get();
    tokens->ClearObject(tokens->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x007FCA90
bool GUI::GUICharGenBase::HandleMessage(const CharGenEndMessage &message)
{
    CCModule *mod = g_clientExoApp->GetModule();
    if (mod != 0)
    {
        if (message.isLevelUp == 0)
        {
            GameModeController *h = g_clientExoApp->gameModeController;
            GameMode *d = h->modes[9];
            GameModeLoadingData *g = new GameModeLoadingData(7, &static_cast<GameModeLoading *>(d)->arrivalPoint);
            g_clientExoApp->SetGameMode(9, 1, g);
        }
        else
        {
            if (message.creatureId == g_clientExoApp->GetParty()->GetHero() && message.unkC == 1)
            {
                SendTelemetry();
            }
        }
        ObjectId attr = mod->CGameObject_data.Get();
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = attr;
        ev->SetObject(0, message.creatureId);
        ev->type = 0x3b;
        ev->SetInteger(0, message.isLevelUp);
        ev->SetInteger(1, message.unkC);
        g_clientExoApp->aiMaster->DeliverNow(attr, attr, 10, ev);
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0)
        {
            if (g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCCreature *cr = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
                if (cr != 0)
                {
                    if (!cr->canLevelUp.Get() && message.creatureId == g_clientExoApp->GetParty()->GetHero() &&
                        message.unkC == 1)
                    {
                        if (message.isLevelUp != 0)
                        {
                            g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                            goto L12;
                        }
                    }
                    else
                    {
                        if (message.isLevelUp != 0)
                            goto end;
                    }
                    g_clientExoApp->saveGame->RecordStorySoFarLevelUp();
                    IGUISystem *gs = g_clientExoApp->guiSystem;
                    if (gs != 0)
                    {
                        GUI::GUICharGen *sc = dynamic_cast<GUI::GUICharGen *>(gs->Scene(1));
                        if (sc != 0 && sc->paperdoll110 != 0)
                        {
                            sc->paperdoll110->UpdateCharacterPortrait();
                            GUI::WriteHeroStatsXml(sc->paperdoll110);
                        }
                    }
                }
            }
        }
    L12:
        if (message.isLevelUp == 0)
            g_clientExoApp->aiMaster->Update(0);
    }
end:
    ClearCreature(L"CharGenCreature");
    return true;
}

namespace GUI
{
#pragma warning(pop)

// FUNCTION: 0x007FCD90
bool GUICharGenBase::HandleMessage(const CharGenAssignAttributeMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x32;
    event->SetInteger(0, message.attributeId);
    event->SetInteger(1, message.attributeDelta);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x007FCE60
bool GUICharGenBase::HandleMessage(const CharGenAssignAbilityMessage &message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        ObjectId creator = module->CGameObject_data.Get();
        CScriptEvent *event = new CScriptEvent();
        event->creator = creator;
        event->SetObject(0, message.creatureId);
        event->type = 0x33;
        event->SetInteger(0, message.abilityId);
        event->SetInteger(1, message.unkC);
        g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
        return true;
    }
    return false;
}

// FUNCTION: 0x007FCF60
bool GUICharGenBase::HandleMessage(const AutoLevelUpMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.value);
    event->type = 0x38;
    AIMaster *ai = g_clientExoApp->aiMaster;
    ai->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x007FD010
void GUICharGenBase::RegisterHandler_ResetMessage()
{
    ResetHandler *handler = new ResetHandler;
    LinkGameMessageClass<ResetMessage>(ResetMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(reinterpret_cast<unsigned int *>(&s_classInfo),
                                                        reinterpret_cast<unsigned int *>(&ResetMessage::s_classInfo),
                                                        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x007FD0A0
void GUICharGenBase::RegisterHandler_CharGenEndMessage()
{
    CharGenEndHandler *handler = new CharGenEndHandler;
    LinkGameMessageClass<CharGenEndMessage>(CharGenEndMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenEndMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}

} // namespace GUI

// From
// src/GUI/0x007FD130_GUI_GUICharGenBase_RegisterHandler_CharGenAssignAttributeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenAssignAttributeMessage,
                                                        &GUI::GUICharGenBase::HandleMessage>
    AttributeHandler;

template <> inline AttributeHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUICharGenBase::*Callback)(const ::CharGenAssignAttributeMessage &message);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUICharGenBase::HandleMessage;
}

// FUNCTION: 0x007FD130
void GUI::GUICharGenBase::RegisterHandler_CharGenAssignAttributeMessage()
{
    AttributeHandler *h = new AttributeHandler();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register((unsigned int *)&s_classInfo, (unsigned int *)&CharGenAssignAttributeMessage::s_classInfo,
                  (unsigned int)h);
}

namespace GUI
{
// FUNCTION: 0x007FD1C0
void GUICharGenBase::RegisterHandler_CharGenAssignAbilityMessage()
{
    AbilityHandler *handler = new AbilityHandler;
    LinkGameMessageClass<CharGenAssignAbilityMessage>(CharGenAssignAbilityMessage::GetType::s_guard);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenAssignAbilityMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

} // namespace GUI

// From
// src/GUI/0x007FD250_GUI_GUICharGenBase_RegisterHandler_AutoLevelUpMessage.cpp
// FUNCTION: 0x007FD250
void GUI::GUICharGenBase::RegisterHandler_AutoLevelUpMessage()
{
    Handler *h = new Handler;
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AutoLevelUpMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&AutoLevelUpMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x007FD2E0_GUI_GUICharGenBase_RegisterMessageHandlers.cpp
// FUNCTION: 0x007FD2E0
void GUI::GUICharGenBase::RegisterMessageHandlers()
{
    static unsigned char s_registered;
    if (s_registered != 0)
    {
        return;
    }
    s_registered = 1;
    GUICharGenBase *self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_ResetMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenEndMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUICharGenBase *)MessageRegistry::Get();
    self->RegisterHandler_AutoLevelUpMessage();
}

namespace GUI
{
// FUNCTION: 0x007FD930
GUICharGenBase::GUICharGenBase(const ECBase::ECString &name, int behaviourMask)
    : GUIScene(name, name, 3, behaviourMask, 0)
{
    field0xC0 = -1;
    RegisterMessageText<CharGenStartMessage>(L"CharGenStartMessage");
    RegisterMessageText<ResetMessage>(L"ResetMessage");
    RegisterMessageText<CharGenEndMessage>(L"CharGenEndMessage");
    RegisterMessageText<CharGenAssignAttributeMessage>(L"CharGenAssignAttributeMessage");
    RegisterMessageText<CharGenAssignAbilityMessage>(L"CharGenAssignAbilityMessage");
    RegisterMessageText<AutoLevelUpMessage>(L"AutoLevelUpMessage");
    RegisterMessageText<LoadSeededCharactersMessage>(L"LoadSeededCharactersMessage");
    RegisterMessageText<UpdatePaperDollFromSeededCharacterMessage>(L"UpdatePaperDollFromSeededCharacterMessage");
}
} // namespace GUI
