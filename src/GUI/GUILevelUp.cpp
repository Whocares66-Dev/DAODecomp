// The original translation unit of the object 0x00733BF0..0x00734360 (tools/tu_map.py), functions in exe order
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

#include "GUI/GUILevelUp.h"
#include "CharGenSelectLevelupClassMessage.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUILevelUp::s_classInfo = {-1, 0};

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenStartMessage,
                                                        &GUI::GUILevelUp::HandleMessage>
    StartHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILevelUp, CharGenSelectLevelupClassMessage,
                                                        &GUI::GUILevelUp::HandleMessage>
    SelectClassHandler;

template <> inline StartHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILevelUp::*Callback)(const CharGenStartMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUILevelUp::HandleMessage_CharGenStartMessage;
}

template <> inline SelectClassHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILevelUp::*Callback)(const CharGenSelectLevelupClassMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage;
}

static __forceinline void LinkGameMessage(unsigned int &guard, Messages::ClassInfo &info)
{
    if ((guard & 1) == 0)
    {
        guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        info.parent = &Messages::GameMessage::s_classInfo;
    }
}

namespace GUI
{
// FUNCTION: 0x00733BF0
int GUICharGenBase::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
        GUICharGenBase::RegisterMessageHandlers();
    }
} // HACK(0x00733BF0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

// FUNCTION: 0x00733C60
Messages::ClassInfo *GUICharGenBase::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733CB0
GUILevelUp::GUILevelUp(const GUILevelUp &src) : GUICharGenBase(src)
{
}

// FUNCTION: 0x00733D10
bool GUILevelUp::HandleMessage_CharGenStartMessage(const CharGenStartMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x2C;
    event->SetInteger(0, message.isLevelUp);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x00733DD0
bool GUILevelUp::HandleMessage_CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage &message)
{
    CCModule *module = g_clientExoApp->GetModule();
    ObjectId creator = module->CGameObject_data.Get();
    CScriptEvent *event = new CScriptEvent();
    event->creator = creator;
    event->SetObject(0, message.creatureId);
    event->type = 0x34;
    event->SetInteger(0, message.classId);
    g_clientExoApp->aiMaster->DeliverNow(creator, creator, 10, event);
    return true;
}

// FUNCTION: 0x00733E90
void GUILevelUp::RegisterHandler_CharGenStartMessage()
{
    StartHandler *handler = new StartHandler;
    LinkGameMessage(CharGenStartMessage::GetType::s_guard, CharGenStartMessage::s_classInfo);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenStartMessage::s_classInfo), reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00733F40
void GUILevelUp::RegisterHandler_CharGenSelectLevelupClassMessage()
{
    SelectClassHandler *handler = new SelectClassHandler;
    LinkGameMessage(CharGenSelectLevelupClassMessage::GetType::s_guard, CharGenSelectLevelupClassMessage::s_classInfo);
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&CharGenSelectLevelupClassMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00733FF0
SmartData::SmartObject *GUICharGenBase::Clone()
{
    return new GUICharGenBase(*this);
}

} // namespace GUI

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

namespace GUI
{
// FUNCTION: 0x00734080
SmartData::SmartObject *GUILevelUp::Clone()
{
    return new GUILevelUp(*this);
}

// FUNCTION: 0x007340F0
void GUILevelUp::RegisterMessageHandlers()
{
    GUICharGenBase::RegisterMessageHandlers();
    GUILevelUp *self = reinterpret_cast<GUILevelUp *>(MessageRegistry::Get());
    self->RegisterHandler_CharGenStartMessage();
    self = reinterpret_cast<GUILevelUp *>(MessageRegistry::Get());
    self->RegisterHandler_CharGenSelectLevelupClassMessage();
}

// FUNCTION: 0x00734110
int GUILevelUp::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        GUICharGenBase::RegisterClass();
        GUILevelUp::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00734230
GUILevelUp::GUILevelUp() : GUICharGenBase(L"LevelUp", 8)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILevelUp", this);
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectLevelupClassMessage>(L"CharGenSelectLevelupClassMessage");
}
} // namespace GUI
