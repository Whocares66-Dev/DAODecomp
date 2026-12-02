#include "GUI/GUILevelUp.h"

#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CharGenSelectLevelupClassMessage.h"
#include "CharGenStartMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUILevelUp::s_classInfo = {-1, 0};

// CharGenSelectLevelupClassMessage's type-init guard (its GetType/InitType,
// src/Messaging/CharGenSelectLevelupClassMessage.cpp).

template <> void MessageFactoryRegistry::RegisterText<CharGenSelectLevelupClassMessage>(const ECBase::ECString &);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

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

// FUNCTION: 0x00733940
GUILevelUp::~GUILevelUp()
{
}

// FUNCTION: 0x00733AA0
Messages::ClassInfo *GUILevelUp::GetClassInfo()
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
    event->SetObject(0, message.field4);
    event->type = 0x2C;
    event->SetInteger(0, message.field8);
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

// The executable leaves eax as is when already registered.
#pragma warning(push)
#pragma warning(disable : 4716)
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
#pragma warning(pop)

// FUNCTION: 0x00734230
GUILevelUp::GUILevelUp() : GUICharGenBase(L"LevelUp", 8)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUILevelUp", this);
    MessageFactoryRegistry::Get()->RegisterText<CharGenSelectLevelupClassMessage>(L"CharGenSelectLevelupClassMessage");
}

} // namespace GUI
