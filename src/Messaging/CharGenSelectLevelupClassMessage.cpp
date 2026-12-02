// The original translation unit of the object 0x00733930..0x00733BF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectLevelupClassMessage::s_classInfo = {-1, 0};

unsigned int CharGenSelectLevelupClassMessage::GetType::s_guard;

namespace GUI
{
// FUNCTION: 0x00733940
GUILevelUp::~GUILevelUp()
{
}

} // namespace GUI

// From src/Messaging/0x00733990_CharGenSelectLevelupClassMessage_GetType.cpp
// FUNCTION: 0x00733990
void *CharGenSelectLevelupClassMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007339D0_CharGenSelectLevelupClassMessage_InitType.cpp
// FUNCTION: 0x007339D0
void CharGenSelectLevelupClassMessage::InitType()
{
    if ((CharGenSelectLevelupClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectLevelupClassMessage::GetType::s_guard = CharGenSelectLevelupClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00733A30_CharGenSelectLevelupClassMessage_GetName.cpp
// FUNCTION: 0x00733A30
void *CharGenSelectLevelupClassMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectLevelupClassMessage");
    return (void *)&s_name;
}

namespace GUI
{
// FUNCTION: 0x00733AA0
Messages::ClassInfo *GUILevelUp::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves eax as is when already registered.
#pragma warning(push)
#pragma warning(disable : 4716)
#pragma warning(pop)

} // namespace GUI

// From src/Messaging/0x00733B00_CharGenSelectLevelupClassMessage_Create.cpp
// FUNCTION: 0x00733B00
void *CharGenSelectLevelupClassMessage::Create()
{
    CharGenSelectLevelupClassMessage *p = new CharGenSelectLevelupClassMessage();
    return p;
}

// From src/Messaging/0x00733B80_CharGenSelectLevelupClassMessage_Clone.cpp
// FUNCTION: 0x00733B80
void *CharGenSelectLevelupClassMessage::Clone()
{
    return new CharGenSelectLevelupClassMessage(*this);
}
