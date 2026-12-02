#include "GameModePregame.h"

#include "AddInsManager.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "ECResMan/ResMan.h"
#include "GameModePregameData.h"
#include "Graphics/IMoviePlayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "InputModes.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MusicController.h"
#include "PopupData.h"
#include "RefreshCreditEntriesMessage.h"
#include "Resources.h"
#include "SaveLoadProxy.h"
#include "ShowCreditsMessage.h"
#include "SmartData/TokenManager.h"
#include "SoundManager.h"
#include "IGUISystem.h"
#include "GUI/GUICredits.h"

Messages::ClassInfo GameModePregame::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;
extern Eclipse::IGraphicsInternal *g_graphics;

typedef SmartData::Attribute<ECBase::ECString> CreditEntry;
typedef ECBase::ECDynArray<CreditEntry> CreditEntries;

// The executable calls these vector operations out of line in this unit.
template <> void std::vector<CreditEntry>::push_back(const CreditEntry &);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);
template <> std::vector<AddInRecord>::vector(const std::vector<AddInRecord> &);
template <> std::vector<AddInRecord>::~vector();
template <> std::vector<ECBase::ECString>::~vector();

template <> ECBase::ECDynArray<CreditEntry>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
template <> void CreditEntries::Clear(bool);
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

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

static __forceinline void SetMenuTheme(const ECBase::ECString &name)
{
    MusicController *music = SoundManager::Get()->music;
    music->SetTheme(const_cast<ECBase::ECString &>(name), false);
}

static __forceinline AddInRecord &GetCreditRecord(std::vector<AddInRecord> &records, unsigned int index)
{
    return index < records.size() ? records[index] : ECBase::ECDynArray<AddInRecord>::s_default;
}

static __forceinline void AppendCredit(CreditEntries *entries, const ECBase::ECString &text)
{
    entries->push_back(text);
}

static __forceinline void AppendCreditsFile(ECBase::ECDynArray<ECBase::ECString> *files, const ECBase::ECString &name)
{
    files->push_back(GameModePregame::MakeCreditsFileName(name));
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage,
                                                        &GameModePregame::HandleMessage>
    ShowCreditsHandler;

template <> inline ShowCreditsHandler::MemberFunctionMessageHandler()
{
    typedef bool (GameModePregame::*Callback)(const ShowCreditsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModePregame::HandleMessage_ShowCreditsMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage,
                                                        &GameModePregame::HandleMessage>
    RefreshCreditsHandler;
template <> inline RefreshCreditsHandler::MemberFunctionMessageHandler()
{
    typedef bool (GameModePregame::*Callback)(const RefreshCreditEntriesMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GameModePregame::HandleMessage_RefreshCreditEntriesMessage;
}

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
    field84 = request->unk4;
    return true;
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
        if (field84 != -1)
        {
            gui->ShowAndPushScene(field84);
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

template <> void *ECBase::ECDynArray<ECBase::ECString>::At(unsigned int n);

// FUNCTION: 0x0064D050
bool GameModePregame::HandleMessage_ShowCreditsMessage(ShowCreditsData *message)
{
    const ShowCreditsMessage &msg = *reinterpret_cast<const ShowCreditsMessage *>(message);
    GUI::GUICredits *scene = static_cast<GUI::GUICredits *>(g_clientExoApp->GetGUISystem()->Scene(0x3e));
    if (scene != 0)
    {
        if (msg.creditsFileIndex < memberB8.InlineSize())
        {
            reinterpret_cast<ECBase::ECString &>(scene->credits) =
                *(ECBase::ECString *)memberB8.At(msg.creditsFileIndex);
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowCreditsMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame()
{
}

// FUNCTION: 0x0064D370
Messages::ClassInfo *GameModePregame::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0064D450
GameModePregame::GameModePregame(const GameModePregame &other)
    : GameMode(other), field84(other.field84), popup(other.popup), member8C(other.member8C), member9C(other.member9C),
      memberB8(other.memberB8)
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

    std::vector<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&RefreshCreditEntriesMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0064DB30
void GameModePregame::RegisterMessageHandlers()
{
    GameModePregame *self = (GameModePregame *)MessageRegistry::Get();
    self->RegisterHandler_RefreshCreditEntriesMessage();
    self = (GameModePregame *)MessageRegistry::Get();
    self->RegisterHandler_ShowCreditsMessage();
}

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x0064DB50
int GameModePregame::RegisterClass()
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
#pragma warning(pop)
