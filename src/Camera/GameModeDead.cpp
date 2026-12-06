#include "PCH/GamePCH.h"
#include "GameModeDead.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "AIMaster.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "CameraRig.h"
#include "DeathResurrectPartyMessage.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "IGUISystem.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "NoWinClassMacros.h"
#include "OnlineFeatures.h"
#include "SaveLoadProxy.h"

extern CClientExoApp *g_clientExoApp;

Messages::ClassInfo GameModeDead::s_classInfo = {-1, 0};

void *GetControlledCreature(); // 0x00694990

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeDead, DeathResurrectPartyMessage,
                                                        &GameModeDead::HandleMessage>
    DeathResurrectPartyHandler;

template <> inline DeathResurrectPartyHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeDead::HandleMessage_DeathResurrectPartyMessage);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeDead::IsBaseMode()
{
    return 1;
}

// FUNCTION: 0x00917480
int GameModeDead::vf78(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeDead::vf7C()
{
    return 1;
}
