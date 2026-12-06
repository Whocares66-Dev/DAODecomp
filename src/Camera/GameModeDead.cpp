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

// FUNCTION: 0x0076DFE0
GameModeDead::~GameModeDead()
{
}

// FUNCTION: 0x0076E000
void GameModeDead::Update(float dt)
{
    GameMode::Update(dt);
    GameMode::ProcessGUIRequest();
}

// FUNCTION: 0x0076E050
Messages::ClassInfo *GameModeDead::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076E0A0
GameModeDead::GameModeDead(int a, int b) : GameMode(a, (void *)b)
{
    modeNumber = 2;
    disablesSaving = true;
    enablesSaving = false;
}

// FUNCTION: 0x0076E0F0
void GameModeDead::Enter()
{
    if (EclipseGame::Get() != 0)
    {
        ECBase::ECString text;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        float z = creature->position.z;
        float y = creature->position.y;
        float x = creature->position.x;
        ECBase::ECString::Format(&text, L"%hs/%.2f/%.2f/%.2f",
                                 g_clientExoApp->GetModule()->CurrentArea()->GetResRef().GetBuffer(), (double)x,
                                 (double)y, (double)z);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43505444, &text, 0);
    }
    GameMode::Enter();
    cameraRig->SetCollisionMode(0, true);
    g_clientExoApp->saveLoadProxy->ChooseHeroAndRefreshSaves();
    g_clientExoApp->guiSystem->ShowDeathScreen();
    ActivateInputMode(0, L"GameModeDead");
}

// FUNCTION: 0x0076E2D0
void GameModeDead::Leave(int arg)
{
    g_clientExoApp->guiSystem->CloseDeathScreen();
    g_clientExoApp->guiSystem->PopAllFullScreens();
    {
        DeactivateInputMode(0, L"GameModeDead");
    }
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076E380
SmartData::SmartObject *GameModeDead::Clone()
{
    return new GameModeDead(*this);
}

// FUNCTION: 0x0076E400
bool GameModeDead::HandleMessage_DeathResurrectPartyMessage(const ::DeathResurrectPartyMessage &)
{
    CCModule *module = g_clientExoApp->GetModule();
    unsigned int moduleId = module->CGameObject_data.Get();
    CCCreature *creature = static_cast<CCCreature *>(GetControlledCreature());
    if (creature != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = moduleId;
        ev->SetObject(0, creature->CGameObject_data.Get());
        ev->type = 0x3d;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, ev);
    }
    return true;
}

// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    DeathResurrectPartyHandler *h = new DeathResurrectPartyHandler();
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0)
    {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DeathResurrectPartyMessage::s_classInfo, h);
}

// FUNCTION: 0x0076E550
void GameModeDead::RegisterMessageHandlers()
{
    GameModeDead *self = reinterpret_cast<GameModeDead *>(MessageRegistry::Get());
    self->RegisterHandler_DeathResurrectPartyMessage();
}

// FUNCTION: 0x0076E560
void GameModeDead::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeDead::RegisterMessageHandlers();
    }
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
