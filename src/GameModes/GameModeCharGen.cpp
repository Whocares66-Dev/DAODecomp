// The original translation unit of the object 0x00719200..0x00719990 (tools/tu_map.py), functions in exe order.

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
#include "Game/ScriptConstants.h"

extern CClientExoApp *g_clientExoApp;
extern GUI::ScaleformManager *g_scaleformManager;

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
GameModeCharGen::GameModeCharGen(GameModeController *a, CameraRig *b) : GameMode(a, b)
{
    levelUp = false;
    wasPaused = false;
    finished = false;
    modeNumber = ScriptConst::GM_CHARGEN;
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

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModeCharGen::RunsWorld()
{
    return 0;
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

// Folded with GameModeController's ShutDownToStartMenuMessage handler (0x006400C0).
bool GameModeCharGen::HandleMessage(const ::ExitToStartMenuMessage &)
{
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}

// FUNCTION: 0x007192A0
bool GameModeCharGen::HandleMessage(const CharGenGoBackMessage &message)
{
    GuiMovie *movie = g_scaleformManager->FindMovie(s_charGenScreenName);
    if (movie != 0)
    {
        GFxValue result;
        movie->Invoke("CharGen.GoBack", &result, 0, 0);
    }
    return true;
}

// FUNCTION: 0x007192E0 [thunk]:GameModeCharGen::`vector deleting destructor'

// FUNCTION: 0x007192F0 [thunk]:GameModeCharGen::`vector deleting destructor'

// FUNCTION: 0x00719300 [thunk]:GameModeCharGen::`vector deleting destructor'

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

// FUNCTION: 0x007193A0 GameModeCharGen::`scalar deleting destructor'

// FUNCTION: 0x007193C0
void GameModeCharGen::Update(float dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    ai->Update(0);
    UpdateInputContext();
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharGen *charGen = GUI::GUICharGen::FromSystem(*gui);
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
bool GameModeCharGen::HandleMessage(const FindAbilityChainsMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    if (creature != 0)
    {
        creature->GetStats()->FindAbilityChains(message.abilityKind, message.showInCharGenMask);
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
        GUI::GUICharGen *charGen = GUI::GUICharGen::FromSystem(*gui);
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
    GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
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
            gui->ShowOnlyFullScreen(ScriptConst::GUI_LEVEL_UP);
        }
        else
        {
            gui->ShowOnlyFullScreen(ScriptConst::GUI_CHAR_GEN);
            Animation::AnimationManager::Get()->SetPaused(false);
        }
    }
    cameraRig->SetCollisionMode(0, true);
}

// FUNCTION: 0x00719690
void GameModeCharGen::Leave(int arg)
{
    DeactivateInputMode(0, L"GameModeCharGen");
    g_clientExoApp->guiSystem->CloseScene(ScriptConst::GUI_CHAR_GEN);
    GameMode::Leave(arg);
    CClientExoApp *app = g_clientExoApp;
    if (app->pausedFlag.Get() && !wasPaused)
    {
        app->SetPaused(false, false);
    }
    GUI::GUIPaperdoll::Shutdown();
}

// FUNCTION: 0x00719760 MessageRegistry::RegisterHandler<GameModeCharGen,FindAbilityChainsMessage,{GameModeCharGen::HandleMessage,0}>

// FUNCTION: 0x007197F0 MessageRegistry::RegisterHandler<GameModeCharGen,ExitToStartMenuMessage,{GameModeCharGen::HandleMessage,0}>

// FUNCTION: 0x00719880 MessageRegistry::RegisterHandler<GameModeCharGen,CharGenGoBackMessage,{GameModeCharGen::HandleMessage,0}>

// FUNCTION: 0x00719910
void GameModeCharGen::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GameModeCharGen, FindAbilityChainsMessage, &GameModeCharGen::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeCharGen, ExitToStartMenuMessage, &GameModeCharGen::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeCharGen, CharGenGoBackMessage, &GameModeCharGen::HandleMessage>();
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

// FUNCTION: 0x00AD1FB0 `dynamic initializer for 'GameModeCharGen::s_charGenScreenName''
// FUNCTION: 0x00AD7670 `dynamic atexit destructor for 'GameModeCharGen::s_charGenScreenName''
ECBase::ECString GameModeCharGen::s_charGenScreenName(L"CharGen");
