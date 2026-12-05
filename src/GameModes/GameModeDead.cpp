#include "PCH/GamePCH.h"
#include "GameModeDead.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "DeathResurrectPartyMessage.h"
#include "IGUISystem.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECString.h"
#include "NoWinClassMacros.h"
#include "CCArea.h"
#include "CameraRig.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "SaveLoadProxy.h"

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

// FUNCTION: 0x00AD2BB0 `dynamic initializer for 'DAT_00c377dc''
// FUNCTION: 0x00AD7DC0 `dynamic atexit destructor for 'DAT_00c377dc''
MapWithDescriptor DAT_00c377dc((LocString()));
// FUNCTION: 0x00AD2BE0 `dynamic initializer for 'DAT_00c37814''
// FUNCTION: 0x00AD7DD0 `dynamic atexit destructor for 'DAT_00c37814''
MapWithDescriptor DAT_00c37814((LocString()));
// FUNCTION: 0x00AD2C10 `dynamic initializer for 'DAT_00c3784c''
// FUNCTION: 0x00AD7DE0 `dynamic atexit destructor for 'DAT_00c3784c''
MapWithDescriptor DAT_00c3784c((LocString()));
// FUNCTION: 0x00AD2C40 `dynamic initializer for 'DAT_00c37884''
// FUNCTION: 0x00AD7DF0 `dynamic atexit destructor for 'DAT_00c37884''
MapWithDescriptor DAT_00c37884((LocString()));
