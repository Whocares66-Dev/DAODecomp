// The original translation unit of the object 0x00719200..0x007199D0 (tools/tu_map.py), functions in exe order.

#include "PCH/GamePCH.h"
#include "GameModeCharGen.h"
#include "MapWithDescriptor.h"
#include "LocString.h"
#include "ECBase/ECString.h"
#include "GameMode.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CameraRig.h"
#include "IGUISystem.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "FindAbilityChainsMessage.h"
#include "ExitToStartMenuMessage.h"
#include "CharGenGoBackMessage.h"
#include "Animation/AnimationManager.h"
#include "CRules.h"

extern CClientExoApp *g_clientExoApp;
extern GUI::ScaleformManager *g_scaleformManager;
extern CRules *g_rules;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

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

Messages::ClassInfo GameModeCharGen::s_classInfo = {-1, 0};

// FUNCTION: 0x00AD1EF0 `dynamic initializer for 'DAT_00c363b0''
// FUNCTION: 0x00AD7680 `dynamic atexit destructor for 'DAT_00c363b0''
MapWithDescriptor DAT_00c363b0((LocString()));
// FUNCTION: 0x00AD1F20 `dynamic initializer for 'DAT_00c363e8''
// FUNCTION: 0x00AD7690 `dynamic atexit destructor for 'DAT_00c363e8''
MapWithDescriptor DAT_00c363e8((LocString()));
// FUNCTION: 0x00AD1F50 `dynamic initializer for 'DAT_00c36420''
// FUNCTION: 0x00AD76A0 `dynamic atexit destructor for 'DAT_00c36420''
MapWithDescriptor DAT_00c36420((LocString()));
// FUNCTION: 0x00AD1F80 `dynamic initializer for 'DAT_00c36458''
// FUNCTION: 0x00AD76B0 `dynamic atexit destructor for 'DAT_00c36458''
MapWithDescriptor DAT_00c36458((LocString()));

// FUNCTION: 0x00719200
GameModeCharGen::GameModeCharGen(int a, int b) : GameMode(a, (void *)b)
{
    levelUp = false;
    wasPaused = false;
    finished = false;
    modeNumber = 0xb;
}

// FUNCTION: 0x00719250
bool GameModeCharGen::IsFinished()
{
    return finished;
}

// FUNCTION: 0x00719260
bool GameModeCharGen::IsInterruptible()
{
    return finished == false;
}

// FUNCTION: 0x00719270
GameModeCharGen::~GameModeCharGen()
{
}

// FUNCTION: 0x00719290
void GameModeCharGen::SetFinished()
{
    finished = true;
}

// FUNCTION: 0x007192A0
bool GameModeCharGen::HandleMessage_CharGenGoBackMessage(void *message)
{
    GuiMovie *movie = g_scaleformManager->FindMovie(HandleMessage_CharGenGoBackMessage::s_charGenScreenName);
    if (movie != 0)
    {
        GFxValue result;
        movie->Invoke("CharGen.GoBack", &result, 0, 0);
    }
    return true;
}

// FUNCTION: 0x00719310
Messages::ClassInfo *GameModeCharGen::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00719340
GameModeCharGen::GameModeCharGen(const GameModeCharGen &other) : GameMode(other)
{
    levelUp = other.levelUp;
    wasPaused = other.wasPaused;
    finished = other.finished;
}

// FUNCTION: 0x007193C0
void GameModeCharGen::Update(float dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    ai->Update(0);
    UpdateInputContext();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharGen *charGen = static_cast<GUI::GUICharGen *>(gui->Scene(1));
        if (charGen != 0 && charGen->shown)
        {
            charGen->UpdatePaperdoll(dt);
        }
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party = g_clientExoApp->GetParty();
        party->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
    GameMode::Update(dt);
}

// FUNCTION: 0x00719450
bool GameModeCharGen::HandleMessage_FindAbilityChainsMessage(void *message)
{
    const FindAbilityChainsMessage *request = static_cast<const FindAbilityChainsMessage *>(message);
    CCCreature *creature = g_clientExoApp->GetCreatureById(request->creatureId);
    if (creature != 0)
    {
        creature->GetStats()->FindAbilityChains(request->abilityKind, request->showInCharGenMask);
        return true;
    }
    return false;
}

// FUNCTION: 0x00719490
void GameModeCharGen::RefreshPaperdoll()
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharGen *charGen = static_cast<GUI::GUICharGen *>(gui->Scene(1));
        if (charGen != 0 && charGen->shown)
        {
            charGen->paperdoll110->UpdateCharacterPortrait();
        }
    }
}

// FUNCTION: 0x007194D0
SmartData::SmartObject *GameModeCharGen::Clone()
{
    return new GameModeCharGen(*this);
}

// FUNCTION: 0x00719540
void GameModeCharGen::Enter()
{
    finished = false;
    GameMode::Enter();
    if (levelUp)
    {
        ActivateInputMode(0, L"GameModeCharGen_LevelUp");
    }
    else
    {
        ActivateInputMode(0, L"GameModeCharGen");
    }
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(true, false);
    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
        {
            id = 0xffffffff;
        }
        else
        {
            id = g_clientExoApp->GetControlledCreatureId();
        }
        gui->SetSelectedChar(id);
        if (levelUp)
        {
            gui->ShowOnlyFullScreen(0x2e);
        }
        else
        {
            gui->ShowOnlyFullScreen(1);
            Animation::AnimationManager::Get()->SetPaused(false);
        }
    }
    cameraRig->SetCollisionMode(0, true);
}

// FUNCTION: 0x00719690
void GameModeCharGen::Leave(int arg)
{
    DeactivateInputMode(0, L"GameModeCharGen");
    g_clientExoApp->guiSystem->CloseScene(1);
    GameMode::Leave(arg);
    CClientExoApp *app = g_clientExoApp;
    if (app->pausedFlag.Get() && !wasPaused)
    {
        app->SetPaused(false, false);
    }
    GUI::GUIPaperdoll::Shutdown();
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, FindAbilityChainsMessage,
                                                        &GameModeCharGen::HandleMessage>
    CharGenFindAbilityChainsHandler;

template <> inline CharGenFindAbilityChainsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_FindAbilityChainsMessage);
}

// FUNCTION: 0x00719760
void GameModeCharGen::RegisterHandler_FindAbilityChainsMessage()
{
    CharGenFindAbilityChainsHandler *h = new CharGenFindAbilityChainsHandler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0)
    {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &FindAbilityChainsMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, ExitToStartMenuMessage,
                                                        &GameModeCharGen::HandleMessage>
    ExitToStartMenuHandler;

template <> inline ExitToStartMenuHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
}

// FUNCTION: 0x007197F0
void GameModeCharGen::RegisterHandler_ExitToStartMenuMessage()
{
    ExitToStartMenuHandler *h = new ExitToStartMenuHandler();
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ExitToStartMenuMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, CharGenGoBackMessage,
                                                        &GameModeCharGen::HandleMessage>
    CharGenGoBackHandler;

template <> inline CharGenGoBackHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCharGen::HandleMessage_CharGenGoBackMessage);
}

// FUNCTION: 0x00719880
void GameModeCharGen::RegisterHandler_CharGenGoBackMessage()
{
    CharGenGoBackHandler *h = new CharGenGoBackHandler();
    if ((CharGenGoBackMessage::GetType::s_guard & 1) == 0)
    {
        CharGenGoBackMessage::GetType::s_guard = CharGenGoBackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenGoBackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CharGenGoBackMessage::s_classInfo, h);
}

// FUNCTION: 0x00719910
void GameModeCharGen::RegisterMessageHandlers()
{
    GameModeCharGen *self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeCharGen *)MessageRegistry::Get();
    self->RegisterHandler_CharGenGoBackMessage();
}

// FUNCTION: 0x00719940
void GameModeCharGen::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeCharGen::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00AD1FB0 `dynamic initializer for 'GameModeCharGen::HandleMessage_CharGenGoBackMessage::s_charGenScreenName''
// FUNCTION: 0x00AD7670 `dynamic atexit destructor for 'GameModeCharGen::HandleMessage_CharGenGoBackMessage::s_charGenScreenName''
ECBase::ECString GameModeCharGen::HandleMessage_CharGenGoBackMessage::s_charGenScreenName(L"CharGen");

// FUNCTION: 0x00719990
int GetAbilityType(unsigned int ability, int hint)
{
    int value = hint;
    if (value == 0)
    {
        if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &value))
        {
            value = 0;
        }
    }
    return value;
}
