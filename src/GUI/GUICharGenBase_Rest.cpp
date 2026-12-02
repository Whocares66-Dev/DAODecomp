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

Messages::ClassInfo GUI::GUICharGenBase::s_classInfo = {-1, 0};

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
}
#pragma warning(pop)

// FUNCTION: 0x00733C60
Messages::ClassInfo *GUICharGenBase::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733FF0
SmartData::SmartObject *GUICharGenBase::Clone()
{
    return new GUICharGenBase(*this);
}

// FUNCTION: 0x007FC540
bool GUICharGenBase::HandleMessage(const ResetMessage &)
{
    g_clientExoApp->NewSaveGame();
    return true;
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

// The implicit destructor (a jump to GUIScene's); the linker folds the other scene classes' copies into this one.
// FUNCTION: 0x00733930 GUI::GUICharGenBase::~GUICharGenBase
