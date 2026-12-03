// The original translation unit of the object 0x00733930..0x00733BF0 (tools/tu_map.py), functions in exe order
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
#pragma warning(pop)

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

// The implicit destructor (a jump to GUIScene's); the linker folds the other scene classes' copies into this one.
// FUNCTION: 0x00733930 GUI::GUICharGenBase::~GUICharGenBase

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectLevelupClassMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectLevelupClassMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectLevelupClassMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectLevelupClassMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x007738C0
void CharGenSelectLevelupClassMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&classId);
}
