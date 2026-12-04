// The original translation unit of the object 0x007FC540..0x007FC550 (tools/tu_map.py), functions in exe order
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

Messages::ClassInfo GUI::GUICharGenBase::s_classInfo = {-1, 0};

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
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const ResetMessage &)>(&GUI::GUICharGenBase::HandleMessage));
}

template <> inline CharGenEndHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(
        static_cast<bool (GUI::GUICharGenBase::*)(const CharGenEndMessage &)>(&GUI::GUICharGenBase::HandleMessage));
}

template <> inline AbilityHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::GUICharGenBase::*)(const CharGenAssignAbilityMessage &)>(
        &GUI::GUICharGenBase::HandleMessage));
}

namespace GUI
{
// The inherited declaration returns int, but this override leaves EAX
// unspecified.
#pragma warning(push)
#pragma warning(disable : 4716)
#pragma warning(pop)

// FUNCTION: 0x007FC540
bool GUICharGenBase::HandleMessage(const ResetMessage &)
{
    g_clientExoApp->NewSaveGame();
    return true;
}

} // namespace GUI

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

}
