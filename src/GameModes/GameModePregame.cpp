// The original translation unit of the object 0x0064CA30..0x0064DBA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GameMode.h"
#include "MapWithDescriptor.h"
#include "TutorialControl.h"
#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "NextPageMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PrevPageMessage.h"
#include "CameraRig.h"
#include "GameModeController.h"
#include "LodManager.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "PlayerSteering.h"
#include <windows.h>
#include "InputModes.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECHashParams.h"

namespace SmartData
{
template <>
bool operator== <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(
    const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> &a,
    const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> &b);

}

#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Input.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "SmartData/TokenManager.h"
#include "Eclipse/IPlatform.h"
#include "GUI/DragonAgeGUISystem.h"
#undef GameModeData

extern LodManager g_lodManager;

void *GetControlledCreature();

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    static_cast<InputModes *>(InputModes::Get())->Deactivate(&slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

class GameModeController;

class CameraRig;

extern CClientExoApp *g_clientExoApp;

static __forceinline void SetCursorText(IGUISystem *gui, const ECBase::ECString &text)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&text));
}

static __forceinline int GetLastAxisX(const GameMode *mode)
{
    return mode->lastAxis.x;
}

static __forceinline int GetLastAxisY(const GameMode *mode)
{
    return mode->lastAxis.y;
}

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" DWORD __stdcall GetTickCount();

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

// The token manager's object is cleared by name: the name is the caller's
// temporary.
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#include "GameModePregame.h"
#include "AddInsManager.h"
#include "CClientOptions.h"
#include "ECResMan/ResMan.h"
#include "GameModePregameData.h"
#include "Graphics/IMoviePlayer.h"
#include "LocString.h"
#include "MusicController.h"
#include "PopupData.h"
#include "RefreshCreditEntriesMessage.h"
#include "Resources.h"
#include "ShowCreditsMessage.h"
#include "SoundManager.h"
#include "IGUISystem.h"
#include "GUI/GUICredits.h"

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

Messages::ClassInfo GameModePregame::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;

typedef SmartData::Attribute<ECBase::ECString> CreditEntry;

typedef ECBase::ECDynArray<CreditEntry> CreditEntries;

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline void SetMenuTheme(const ECBase::ECString &name)
{
    MusicController *music = SoundManager::Get()->music;
    music->SetTheme(const_cast<ECBase::ECString &>(name), false);
}

static __forceinline AddInRecord &GetCreditRecord(ECBase::ECDynArray<AddInRecord> &records, unsigned int index)
{
    return index < records.size() ? records.ElementAt(index) : ECBase::ECDynArray<AddInRecord>::s_default;
}

static __forceinline void AppendCredit(CreditEntries *entries, const ECBase::ECString &text)
{
    entries->push_back(text);
}

static __forceinline void AppendCreditsFile(ECBase::ECDynArray<ECBase::ECString> *files, const ECBase::ECString &name)
{
    files->push_back(GameModePregame::MakeCreditsFileName(name));
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage,
                                                        &GameModePregame::HandleMessage>
    ShowCreditsHandler;

template <> inline ShowCreditsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePregame::HandleMessage_ShowCreditsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage,
                                                        &GameModePregame::HandleMessage>
    RefreshCreditsHandler;

template <> inline RefreshCreditsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePregame::HandleMessage_RefreshCreditEntriesMessage);
}

#include "PCH/GUIPCH.h"

// FUNCTION: 0x0064CA30
bool GameModePregame::AcceptData(void *data)
{
    GameModeData *source = static_cast<GameModeData *>(data);
    GameModePregameData *request = reinterpret_cast<GameModePregameData *>(source->vf18());
    if (request == 0)
    {
        source->FreeContents();
        return false;
    }
    popup = request->popup;
    initialSceneId = request->initialSceneId;
    return true;
}

// From src/Messaging/0x0064CA70_RefreshCreditEntriesMessage_GetType.cpp
// FUNCTION: 0x0064CA70
void *RefreshCreditEntriesMessage::GetType()
{
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshCreditEntriesMessage::GetType::s_guard = RefreshCreditEntriesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064CAB0_ShowCreditsMessage_GetType.cpp
// FUNCTION: 0x0064CAB0
void *ShowCreditsMessage::GetType()
{
    if ((ShowCreditsMessage::GetType::s_guard & 1) == 0)
    {
        ShowCreditsMessage::GetType::s_guard = ShowCreditsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x0064CAF0
inline __declspec(noinline) Messages::ClassInfo *GameMode::StaticClassInfo() throw()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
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

    if (EclipseGame::Get()->f1E8 != 0)
    {
        g_clientExoApp->guiSystem->ShowStartMenu();
    }

    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    if (proxy != 0)
    {
        proxy->ResetForPregame();
    }

    Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    player->Stop();
    player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    player->SetCropToFill(true);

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

    SmartData::Attribute<bool> *firstRun = &g_ClientOptions->firstRun;
    if (firstRun->Get())
    {
        firstRun->Set(false);
        g_ClientOptions->SaveToDragonAgeIni();
    }
}

// FUNCTION: 0x0064CD20
void GameModePregame::Update(float dt)
{
    GameMode::Update(dt);
    ProcessGUIRequest();
    SmartData::Attribute<bool> *showStartMenuContents = &member8C;
    if (!showStartMenuContents->Get())
    {
        // The executable passes the game singleton to the static-state resource
        // check.
        if (reinterpret_cast<Resources *>(EclipseGame::Get())->AreCoreRimFilesLoaded())
        {
            showStartMenuContents->Set(true);
        }
    }
}

// FUNCTION: 0x0064CD70
ECBase::ECString __cdecl GameModePregame::MakeCreditsFileName(const ECBase::ECString &name)
{
    ECBase::ECString lang(L"");
    if (g_ClientOptions != 0)
    {
        lang = *g_ClientOptions->attr118.Get();
    }
    ECBase::ECString lower = name.ToLowerAscii();
    ReplaceAllStr(lower, L" ", L"");
    ECBase::ECString result = lower + L"_" + lang + L".cre";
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

    Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    player->Stop();
    player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    player->SetCropToFill(false);

    if (EclipseGame::Get()->f1E8 != 0)
    {
        g_clientExoApp->guiSystem->CloseStartMenu();
        g_clientExoApp->guiSystem->PopAllFullScreens();
    }
    DeactivateInputMode(L"GameModePregame");
    GameMode::Leave(nextMode);
}

// FUNCTION: 0x0064D050
bool GameModePregame::HandleMessage_ShowCreditsMessage(ShowCreditsData *message)
{
    const ShowCreditsMessage &msg = *reinterpret_cast<const ShowCreditsMessage *>(message);
    GUI::GUICredits *scene = static_cast<GUI::GUICredits *>(g_clientExoApp->GetGUISystem()->Scene(0x3e));
    if (scene != 0)
    {
        if (msg.creditsFileIndex < memberB8.InlineSize())
        {
            scene->credits = *(ECBase::ECString *)memberB8.At(msg.creditsFileIndex);
            SoundManager *sm = SoundManager::Get();
            sm->music->creditsUseChargenTrack = msg.creditsFileIndex != 0;
            static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->GetGUISystem())->ShowAndPushScene(0x3e);
        }
    }
    return true;
}

// FUNCTION: 0x0064D0F0
void GameModePregame::RegisterHandler_ShowCreditsMessage()
{
    ShowCreditsHandler *h = new ShowCreditsHandler();
    if ((ShowCreditsMessage::GetType::s_guard & 1) == 0)
    {
        ShowCreditsMessage::GetType::s_guard = ShowCreditsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCreditsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ShowCreditsMessage::s_classInfo, h);
}

// From src/GameModes/0x0064D180_GameModePregameData_FreeContents.cpp
// FUNCTION: 0x0064D180
void GameModePregameData::FreeContents()
{
    PopupData *p = popup;
    if (p != 0)
    {
        p->~PopupData();
        ::operator delete(p);
        popup = 0;
    }
}

GameModePregameData *CreateGameModePregameDataForVtable()
{
    return new GameModePregameData;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf10()
{
    return 0;
}

int GameModeData::vf14()
{
    return 0;
}

int GameModePregameData::vf18()
{
    return (int)this;
}

// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame()
{
}

// From src/GameModes/0x0064D250_GameMode_GetLoadKind.cpp
// FUNCTION: 0x0064D250
unsigned short GameMode::GetLoadKind()
{
    return 0;
}

// FUNCTION: 0x0064D260
GameMode::GameMode(const GameMode &other)
    : SmartObject(other), cameraRig(other.cameraRig), modeNumber(other.modeNumber), field_0x60(other.field_0x60),
      positionBlendFlag(other.positionBlendFlag), disablesSaving(other.disablesSaving),
      enablesSaving(other.enablesSaving), field_0x6C(other.field_0x6C), enterTime(other.enterTime),
      idleTime(other.idleTime), lastAxis(other.lastAxis), field_0x80(other.field_0x80)
{
}

// From src/GameModes/0x0064D2E0_GameMode_GetClassInfo.cpp
// FUNCTION: 0x0064D2E0
Messages::ClassInfo *GameMode::GetClassInfo()
{
    return (Messages::ClassInfo *)(StaticClassInfo());
}

// FUNCTION: 0x0064D370
Messages::ClassInfo *GameModePregame::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x0064D3A0_GameMode_Clone.cpp
// FUNCTION: 0x0064D3A0
SmartData::SmartObject *GameMode::Clone()
{
    return new GameMode(*this);
}

// FUNCTION: 0x0064D410
void GameMode::RegisterClass()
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
GameModePregame::GameModePregame(const GameModePregame &other)
    : GameMode(other), initialSceneId(other.initialSceneId), popup(other.popup), member8C(other.member8C),
      member9C(other.member9C), memberB8(other.memberB8)
{
}

// FUNCTION: 0x0064D520
GameModePregame::GameModePregame(GameModeController *controller, CameraRig *camera)
    : GameMode(reinterpret_cast<int>(controller), camera), member8C(false), member9C(CreditEntries(0)), memberB8(0)
{
    popup = 0;
    modeNumber = 8;
    disablesSaving = 1;
    enablesSaving = 0;
    SmartData::TokenManager::Get()->RegisterToken(L"GameModePregame", this);
    AddNamedMember(L"ShowStartMenuContents", &member8C);
    AddNamedMember(L"CreditEntryNames", &member9C);
}

// FUNCTION: 0x0064D730
SmartData::SmartObject *GameModePregame::Clone()
{
    return new GameModePregame(*this);
}

// FUNCTION: 0x0064D7A0
bool GameModePregame::HandleMessage_RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage &)
{
    CreditEntries *entries = member9C.GetValueAddress();
    entries->Clear(false);
    ECBase::ECDynArray<ECBase::ECString> *files = &memberB8;
    files->Clear(false);
    AppendCredit(entries, *LocString(0x63788).GetText());
    AppendCreditsFile(files, L"dao");

    ECBase::ECDynArray<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
    int count = records.size();
    for (int i = 0; i < count; ++i)
    {
        ECBase::ECString lower = GetCreditRecord(records, i).w1c.ToLowerAscii();
        ECBase::ECString filename = MakeCreditsFileName(lower);
        if (ECResMan::Manager()->HasResource(filename))
        {
            AppendCredit(entries,
                         *static_cast<const ECBase::ECString *>(GetCreditRecord(records, i).GetLocalizedText()));
            files->push_back(filename);
        }
    }
    return true;
}

// FUNCTION: 0x0064DAA0
void GameModePregame::RegisterHandler_RefreshCreditEntriesMessage()
{
    RefreshCreditsHandler *h = new RefreshCreditsHandler();
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshCreditEntriesMessage::GetType::s_guard = RefreshCreditEntriesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshCreditEntriesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &RefreshCreditEntriesMessage::s_classInfo, h);
}

// FUNCTION: 0x0064DB30
void GameModePregame::RegisterMessageHandlers()
{
    GameModePregame *self = (GameModePregame *)MessageRegistry::Get();
    self->RegisterHandler_RefreshCreditEntriesMessage();
    self = (GameModePregame *)MessageRegistry::Get();
    self->RegisterHandler_ShowCreditsMessage();
}

// FUNCTION: 0x0064DB50
void GameModePregame::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModePregame::RegisterMessageHandlers();
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModePregame::IsInterruptible()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModePregame::TakesData()
{
    return 1;
}

// FUNCTION: 0x00AD0C30 `dynamic initializer for 'DAT_00c348cc''
// FUNCTION: 0x00AD6D50 `dynamic atexit destructor for 'DAT_00c348cc''
MapWithDescriptor DAT_00c348cc((LocString()));
// FUNCTION: 0x00AD0C60 `dynamic initializer for 'DAT_00c34904''
// FUNCTION: 0x00AD6D60 `dynamic atexit destructor for 'DAT_00c34904''
MapWithDescriptor DAT_00c34904((LocString()));
// FUNCTION: 0x00AD0C90 `dynamic initializer for 'DAT_00c3493c''
// FUNCTION: 0x00AD6D70 `dynamic atexit destructor for 'DAT_00c3493c''
MapWithDescriptor DAT_00c3493c((LocString()));
// FUNCTION: 0x00AD0CC0 `dynamic initializer for 'DAT_00c34974''
// FUNCTION: 0x00AD6D80 `dynamic atexit destructor for 'DAT_00c34974''
MapWithDescriptor DAT_00c34974((LocString()));
