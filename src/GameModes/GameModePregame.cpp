// The original translation unit of the object 0x0064CA30..0x0064DBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"

#include "GameModePregame.h"
#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICredits.h"
#include "Game/ScriptConstants.h"
#include "GameModePregameData.h"
#include "Graphics/IMoviePlayer.h"
#include "IGUISystem.h"
#include "InputModes.h"
#include "LocString.h"
#include "MapWithDescriptor.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MusicController.h"
#include "PopupData.h"
#include "RefreshCreditEntriesMessage.h"
#include "SaveLoadProxy.h"
#include "ShowCreditsMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/TokenManager.h"
#include "SoundManager.h"

extern Eclipse::IGraphicsInternal *g_graphics;
extern CClientOptions *g_ClientOptions;

Messages::ClassInfo GameModePregame::s_classInfo = {-1, 0};

typedef ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> > CreditEntries;

// FUNCTION: 0x0064CA30
bool GameModePregame::AcceptData(GameModeData *data)
{
    GameModePregameData *request = data->vf18();
    if (request == 0)
    {
        data->FreeContents();
        return false;
    }
    popup = request->popup;
    initialSceneId = request->initialSceneId;
    return true;
}

// FUNCTION: 0x0064CA70
Messages::ClassInfo *RefreshCreditEntriesMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x0064CAB0
Messages::ClassInfo *ShowCreditsMessage::GetType() const
{
    return StaticClassInfo();
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x0064CAF0
inline Messages::ClassInfo *GameMode::StaticClassInfo() throw()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// MusicController::SetTheme takes a mutable reference but only reads the name.
static inline void SetMenuTheme(const ECBase::ECString &name)
{
    MusicController *music = SoundManager::Get()->music;
    music->SetTheme(const_cast<ECBase::ECString &>(name), false);
}

// FUNCTION: 0x0064CB50
void GameModePregame::Enter()
{
    member8C.Set(false);
    if (g_clientExoApp->GetModule() != 0)
    {
        g_clientExoApp->UnloadModule();
    }
    GameMode::Enter();
    ActivateInputMode(0, L"GameModePregame");

    if (GetEclipseGame()->f1E8 != 0)
    {
        g_clientExoApp->guiSystem->ShowStartMenu();
    }

    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    if (proxy != 0)
    {
        proxy->ResetForPregame();
    }

    g_graphics->GetMoviePlayer()->Stop();
    g_graphics->GetMoviePlayer()->SetCropToFill(true);

    if (SoundManager::Get()->music != 0)
    {
        SetMenuTheme("music/_menu");
    }

    GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        if (popup != 0)
        {
            gui->ShowPopup(popup);
        }
        if (initialSceneId != -1)
        {
            gui->ShowAndPushScene(initialSceneId);
        }
    }

    if (g_ClientOptions->firstRun.Get())
    {
        g_ClientOptions->firstRun.Set(false);
        g_ClientOptions->SaveToDragonAgeIni();
    }
}

// FUNCTION: 0x0064CD20
void GameModePregame::Update(float dt)
{
    GameMode::Update(dt);
    ProcessGUIRequest();
    SmartData::Attribute<bool> &showStartMenuContents = member8C;
    if (!showStartMenuContents.Get() && EclipseGame::Get()->AreCoreRimFilesLoaded())
    {
        showStartMenuContents.Set(true);
    }
}

// FUNCTION: 0x0064CD70
ECBase::ECString __cdecl GameModePregame::MakeCreditsFileName(const ECBase::ECString &name)
{
    ECBase::ECString language(L"");
    if (g_ClientOptions != 0)
    {
        language = *g_ClientOptions->attr118.Get();
    }

    ECBase::ECString lower = name.ToLowerAscii();
    {
        ECBase::ECString empty(L"");
        ECBase::ECString space(L" ");
        lower.ReplaceAll(&space, &empty);
    }
    ECBase::ECString result = lower + L"_" + language + L".cre";
    return result;
}

// FUNCTION: 0x0064CF30
void GameModePregame::Leave(int nextMode)
{
    if (popup != 0)
    {
        delete popup;
        popup = 0;
    }

    g_graphics->GetMoviePlayer()->Stop();
    g_graphics->GetMoviePlayer()->SetCropToFill(false);

    if (GetEclipseGame()->f1E8 != 0)
    {
        g_clientExoApp->guiSystem->CloseStartMenu();
        g_clientExoApp->guiSystem->PopAllFullScreens();
    }
    DeactivateInputMode(0, L"GameModePregame");
    GameMode::Leave(nextMode);
}

// FUNCTION: 0x0064D050
bool GameModePregame::HandleMessage(const ShowCreditsMessage &msg)
{
    const int creditsSceneId = 0x3e;
    GUI::GUICredits *scene = static_cast<GUI::GUICredits *>(g_clientExoApp->GetGUISystem()->Scene(creditsSceneId));
    if (scene != 0)
    {
        ECBase::ECDynArray<ECBase::ECString> &creditsFiles = memberB8;
        if (msg.creditsFileIndex < creditsFiles.InlineSize())
        {
            scene->credits = *creditsFiles.At(msg.creditsFileIndex);
            SoundManager *sound = SoundManager::Get();
            sound->music->creditsUseChargenTrack = msg.creditsFileIndex != 0;
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->GetGUISystem());
            gui->ShowAndPushScene(creditsSceneId);
        }
    }
    return true;
}

// FUNCTION: 0x0064D0F0 MessageRegistry::RegisterHandler<GameModePregame,ShowCreditsMessage,{GameModePregame::HandleMessage,0}>

// FUNCTION: 0x0064D180
void GameModePregameData::FreeContents()
{
    if (popup != 0)
    {
        delete popup;
        popup = 0;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf10()
{
    return 0;
}

GameModeLoadingData *GameModeData::vf14()
{
    return 0;
}

GameModePregameData *GameModePregameData::vf18()
{
    return this;
}

// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame()
{
}

// FUNCTION: 0x0064D250
inline unsigned short GameMode::GetLoadKind()
{
    return 0;
}

// FUNCTION: 0x0064D260
inline GameMode::GameMode(const GameMode &other)
    : SmartObject(other), cameraRig(other.cameraRig), modeNumber(other.modeNumber), field_0x60(other.field_0x60),
      positionBlendFlag(other.positionBlendFlag), disablesSaving(other.disablesSaving),
      enablesSaving(other.enablesSaving), field_0x6C(other.field_0x6C), enterTime(other.enterTime),
      idleTime(other.idleTime), lastAxis(other.lastAxis), field_0x80(other.field_0x80)
{
}

// FUNCTION: 0x0064D2E0
inline Messages::ClassInfo *GameMode::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0064D370
inline Messages::ClassInfo *GameModePregame::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0064D3A0
inline SmartData::SmartObject *GameMode::Clone()
{
    return new GameMode(*this);
}

// FUNCTION: 0x0064D410
inline void GameMode::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        GameMode::RegisterMessageHandlers();
    }
}

bool GameMode::IsInterruptible()
{
    return false;
}

bool GameMode::TakesData()
{
    return false;
}

// FUNCTION: 0x0064D450
inline GameModePregame::GameModePregame(const GameModePregame &other)
    : GameMode(other), initialSceneId(other.initialSceneId), popup(other.popup), member8C(other.member8C),
      member9C(other.member9C), memberB8(other.memberB8)
{
}

// FUNCTION: 0x0064D520
GameModePregame::GameModePregame(GameModeController *controller, CameraRig *camera)
    : GameMode(controller, camera), member8C(false), member9C(CreditEntries(0)), memberB8(0)
{
    popup = 0;
    modeNumber = ScriptConst::GM_PREGAME;
    disablesSaving = 1;
    enablesSaving = 0;
    SmartData::TokenManager::Get()->RegisterToken(L"GameModePregame", this);
    AddNamedMember(L"ShowStartMenuContents", &member8C);
    AddNamedMember(L"CreditEntryNames", &member9C);
}

// FUNCTION: 0x0064D730
inline SmartData::SmartObject *GameModePregame::Clone()
{
    return new GameModePregame(*this);
}

// FUNCTION: 0x0064D7A0
bool GameModePregame::HandleMessage(const RefreshCreditEntriesMessage &)
{
    CreditEntries &entries = *member9C.GetValueAddress();
    entries.Clear(false);
    ECBase::ECDynArray<ECBase::ECString> &creditsFiles = memberB8;
    creditsFiles.Clear(false);
    entries.push_back(*LocString(0x63788).GetText());
    creditsFiles.push_back(MakeCreditsFileName(L"dao"));

    ECBase::ECDynArray<AddInRecord> records(*GetEclipseGame()->GetAddInManager());
    const int count = records.size();
    for (int i = 0; i < count; ++i)
    {
        ECBase::ECString lower = records[i].w1c.ToLowerAscii();
        ECBase::ECString filename = MakeCreditsFileName(lower);
        if (ECResMan::Manager()->HasResource(filename))
        {
            entries.push_back(*records[i].GetLocalizedText());
            creditsFiles.push_back(filename);
        }
    }
    return true;
}

// FUNCTION: 0x0064DAA0 MessageRegistry::RegisterHandler<GameModePregame,RefreshCreditEntriesMessage,{GameModePregame::HandleMessage,0}>

// FUNCTION: 0x0064DB30
void GameModePregame::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GameModePregame, RefreshCreditEntriesMessage, &GameModePregame::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModePregame, ShowCreditsMessage, &GameModePregame::HandleMessage>();
}

// FUNCTION: 0x0064DB50
void GameModePregame::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GameMode::RegisterClass();
        GameModePregame::RegisterMessageHandlers();
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModePregame::IsInterruptible()
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModePregame::TakesData()
{
    return true;
}

// FUNCTION: 0x00AD0C30 `dynamic initializer for 'DAT_00c348cc''
MapWithDescriptor DAT_00c348cc((LocString()));
// FUNCTION: 0x00AD0C60 `dynamic initializer for 'DAT_00c34904''
MapWithDescriptor DAT_00c34904((LocString()));
// FUNCTION: 0x00AD0C90 `dynamic initializer for 'DAT_00c3493c''
MapWithDescriptor DAT_00c3493c((LocString()));
// FUNCTION: 0x00AD0CC0 `dynamic initializer for 'DAT_00c34974''
MapWithDescriptor DAT_00c34974((LocString()));
// FUNCTION: 0x00AD6D50 `dynamic atexit destructor for 'DAT_00c348cc''
// FUNCTION: 0x00AD6D60 `dynamic atexit destructor for 'DAT_00c34904''
// FUNCTION: 0x00AD6D70 `dynamic atexit destructor for 'DAT_00c3493c''
// FUNCTION: 0x00AD6D80 `dynamic atexit destructor for 'DAT_00c34974''
