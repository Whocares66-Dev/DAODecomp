// The original translation unit of the object 0x006DBDA0..0x006DC880 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameModeMovie.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "ECResMan/ResMan.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GameModeController.h"
#include "Graphics/IMoviePlayer.h"
#include "InputModes.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SkipMovieMessage.h"
#include "SoundManager.h"
#include "NoWinClassMacros.h"

Messages::ClassInfo GameModeMovie::s_classInfo = {-1, 0};

static __forceinline void PlayMovieDuckCue(const ECBase::ECString &cue)
{
    SoundManager::Get()->PlayOneShot(const_cast<ECBase::ECString *>(&cue), 0, false, 0);
}

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int &slot, const ECBase::ECString &name)
{
    slot = 0;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void StopSoundPath(ECBase::ECString path)
{
    SoundManager::Get()->StopByPath(&path);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeMovie, SkipMovieMessage, &GameModeMovie::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeMovie::*Callback)(const SkipMovieMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GameModeMovie::HandleMessage_SkipMovieMessage;
}

#include "ECBase/ECString.h"

#include <new>
#include "Stub.h"
#include "SetClientOptionMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"
#include "SmartData/MemberIterator.h"
#include "Input.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "RestoreDefaultsMessage.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/TokenManager.h"
#include "CommitOptionsMessage.h"
#include "OnlineFeatures.h"
#include "IniFile.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "CCCreature.h"
#include "Journal.h"
#include "WorldDatabase.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/FrameBufferEffects.h"
#include "ECLog.h"
#include "EngineServices.h"

extern CClientOptions *g_ClientOptionsSaved;

extern CClientOptions *g_ClientOptionsDefaults;

template <>
inline Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
                                                       &CClientOptions::HandleMessage>::MemberFunctionMessageHandler()
{
    // The handler stores the function word and receiver adjustment together.
    typedef bool (CClientOptions::*Handler)(const SetClientOptionMessage &);
    *reinterpret_cast<Handler *>(&handlerFn) = &CClientOptions::HandleMessage_SetClientOptionMessage;
}

namespace Renderer
{
void __cdecl SetMultisampleRequest(int level);

}

extern bool g_useVSync;

static __forceinline bool IsDifferent(const ECBase::ECString &value, const ECBase::ECString &other)
{
    return const_cast<ECBase::ECString &>(value) != const_cast<ECBase::ECString *>(&other);
}

static __forceinline SmartData::IAttribute *FindOptionMember(SmartData::IAttribute *attribute, unsigned int id)
{
    void *(SmartData::IAttribute::*find)(unsigned int) = &SmartData::IAttribute::FindMember;
    return static_cast<SmartData::IAttribute *>((attribute->*find)(id));
}

static __forceinline SmartData::IAttribute *TabAttribute(SmartData::SmartObject *tab)
{
    // The tab array contains live SmartObjects. IAttribute is their second base
    // at +0x1C.
    return reinterpret_cast<SmartData::IAttribute *>(reinterpret_cast<char *>(tab) + 0x1c);
}

// FUNCTION: 0x006DBDA0
void GameModeMovie::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeMovie");
}

// FUNCTION: 0x006DBE20
void GameModeMovie::Leave(int arg)
{
    GameModeController::RequestCameraReset(this);
    GameMode::Leave(arg);
    DeactivateInputMode(arg, L"GameModeMovie");
}

// From src/Messaging/0x006DBEB0_SkipMovieMessage_GetType.cpp
// FUNCTION: 0x006DBEB0
void *SkipMovieMessage::GetType()
{
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0)
    {
        SkipMovieMessage::GetType::s_guard = SkipMovieMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006DBEF0
bool GameModeMovie::StartMovie(ECBase::ECString *name)
{
    if (g_graphics->GetMoviePlayer() != 0)
    {
        ECBase::ECString local(*name);
        if ((int)name->find(L':', 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local))
        {
            Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            return player->Play(local, false);
        }
        return false;
    }
    return false;
}

typedef bool (CClientOptions::*RestoreDefaultsMethod)(const RestoreDefaultsMessage &);

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage,
                                                        &CClientOptions::HandleMessage>
    RestoreDefaultsHandler;

template <> inline RestoreDefaultsHandler::MemberFunctionMessageHandler()
{
    // The receiver method occupies handlerFn and its adjacent this adjustment.
    RestoreDefaultsMethod method = &CClientOptions::HandleMessage_RestoreDefaultsMessage;
    *reinterpret_cast<RestoreDefaultsMethod *>(&handlerFn) = method;
}

static __forceinline void WriteOptionDefault(IniFile *ini, SmartData::IAttribute *attribute,
                                             const ECBase::ECString &key, const ECBase::ECString &file,
                                             const ECBase::ECString &section)
{
    ini->WriteIniString(attribute->GetText(), file, section, key);
}

static __forceinline const std::pair<int, int> &ResolutionAt(std::vector<std::pair<int, int> > &values,
                                                             unsigned int index)
{
    if (index < values.size())
    {
        return values[index];
    }
    return ECBase::ECDynArray<std::pair<int, int> >::s_default;
}

void SetGraphicsDetailLevel(int level); // 0x00458EB0

void SetTextureQuality(int level); // 0x00459060

// A tab's option by name: the tab from the array's inline bounds check or
// from its out-of-line At.
static __forceinline SmartData::IAttribute *FindTabOption(ECBase::ECDynArray<SmartData::SmartObject *> *tabs,
                                                          unsigned int tab, const ECBase::ECString &name)
{
    return (*tabs->GetOrDefault(tab))->FindMemberByName(name);
}

static __forceinline SmartData::IAttribute *FindTabOptionAt(ECBase::ECDynArray<SmartData::SmartObject *> *tabs,
                                                            unsigned int tab, const ECBase::ECString &name)
{
    return (*static_cast<SmartData::SmartObject **>(tabs->At(tab)))->FindMemberByName(name);
}

static __forceinline void FindOptionPair(ECBase::ECDynArray<SmartData::SmartObject *> *tabs, unsigned int tab,
                                         const ECBase::ECString &name, const ECBase::ECString &savedName,
                                         SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName);
    current = FindTabOption(tabs, tab, name);
}

static __forceinline void FindOptionPairInit(ECBase::ECDynArray<SmartData::SmartObject *> *own, unsigned int tab,
                                             const ECBase::ECString &name, const ECBase::ECString &savedName,
                                             SmartData::IAttribute *&saved, SmartData::IAttribute *&current,
                                             ECBase::ECDynArray<SmartData::SmartObject *> *&tabs)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName);
    tabs = own;
    current = FindTabOption(tabs, tab, name);
}

static __forceinline void FindOptionPairAt(ECBase::ECDynArray<SmartData::SmartObject *> *tabs, unsigned int tab,
                                           const ECBase::ECString &name, const ECBase::ECString &savedName,
                                           SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = (*static_cast<SmartData::SmartObject **>(g_ClientOptionsSaved->tabs.At(tab)))->FindMemberByName(savedName);
    current = FindTabOptionAt(tabs, tab, name);
}

// Keep both option texts alive until the end of the condition.
#define OPTION_CHANGED(find, tab, key)                                                                                 \
    (find(tab, key, key, saved, current), IsDifferent(current->GetText(), saved->GetText()))
#define FIND_OWN(tab, name, savedName, saved, current) FindOptionPair(&tabs, tab, name, savedName, saved, current)
#define FIND_INIT(tab, name, savedName, saved, current)                                                                \
    FindOptionPairInit(&this->tabs, tab, name, savedName, saved, current, groups)
#define FIND(tab, name, savedName, saved, current) FindOptionPair(groups, tab, name, savedName, saved, current)
#define FIND_AT(tab, name, savedName, saved, current) FindOptionPairAt(groups, tab, name, savedName, saved, current)
#undef OPTION_CHANGED
#undef FIND_OWN
#undef FIND_INIT
#undef FIND
#undef FIND_AT

static __forceinline void ClearOptionToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute &>(manager->tokens).GetMemberId(const_cast<ECBase::ECString *>(&name));
    manager->ClearObject(hash);
}

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage,
                                                        &CClientOptions::HandleMessage>
    CommitHandler;

typedef bool (CClientOptions::*CommitMethod)(const CommitOptionsMessage &);

template <> inline CommitHandler::MemberFunctionMessageHandler()
{
    CommitMethod fn = &CClientOptions::HandleMessage_CommitOptionsMessage;
    // The VC8 member pointer fills handlerFn and the adjacent this adjustment.
    *reinterpret_cast<CommitMethod *>(&handlerFn) = fn;
}

inline IniFile::~IniFile()
{
    Clear();
}

static __forceinline void SendTelemetry(CClientOptions *options, unsigned int tab, const ECBase::ECString &name,
                                        unsigned int id)
{
    options->SendOptionTelemetry(tab, const_cast<ECBase::ECString *>(&name), id);
}

// This override leaves the return register as set by its last call.
#pragma warning(disable : 4716)

// FUNCTION: 0x006DBFE0
ECBase::ECString &CClientOptions::GetStartupMovie(unsigned int index)
{
    return *startupMovies[index].GetValueAddress();
}

// From src/App/0x005E3980_CClientOptions_BuildRefreshRateChoices.cpp
#include "Graphics/ExternalDeviceCaps.h"
#include <algorithm>

typedef std::pair<int, int> Resolution;

typedef SmartData::Attribute<int> IntAttribute;

typedef SmartData::Attribute<ECBase::ECString> StringAttribute;

// The lookup body is visible to this caller in the original translation unit.
template <> __declspec(noinline) int ECBase::ECDynArray<Resolution>::IndexOf(const Resolution &value)
{
    iterator found = std::find(begin(), end(), value);
    if (found == end())
        return -1;
    return static_cast<int>(found - begin());
}

static __forceinline bool MatchesAspectRatio(float ratio, float target)
{
    const float tolerance = 0.000001f;
    return !(ratio + tolerance < target) && ratio - tolerance <= target;
}

// FUNCTION: 0x006DC040
void GameModeMovie::Finish()
{
    if (g_graphics->GetMoviePlayer())
    {
        static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer())->Stop();
    }
    if (movieQueue.empty())
    {
        StopSoundPath(L"audio_categories/ducking/OnMovie");
        playing = false;
        if (returnToStartMenu)
        {
            returnToStartMenu = false;
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
}

// FUNCTION: 0x006DC130
bool GameModeMovie::HandleMessage_SkipMovieMessage(const ::SkipMovieMessage &)
{
    if (!g_ClientOptions->firstRun.Get())
    {
        Finish();
    }
    return true;
}

// FUNCTION: 0x006DC160
void GameModeMovie::RegisterHandler_SkipMovieMessage()
{
    Handler *h = new Handler();
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0)
    {
        SkipMovieMessage::GetType::s_guard = SkipMovieMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipMovieMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&SkipMovieMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x006DC1F0
void GameModeMovie::RegisterMessageHandlers()
{
    GameModeMovie *self = reinterpret_cast<GameModeMovie *>(MessageRegistry::Get());
    self->RegisterHandler_SkipMovieMessage();
}

// FUNCTION: 0x006DC200
void GameModeMovie::Update(float dt)
{
    GameMode::Update(dt);
    if (playing && g_graphics->GetMoviePlayer())
    {
        Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        if (!player->IsPlaying())
        {
            ECBase::ECDynArray<ECBase::ECString> *queue = &movieQueue;
            if (queue->size() != 0)
            {
                ECBase::ECString name(*static_cast<ECBase::ECString *>(queue->At(0)));
                queue->RemoveAt(0);
                StartMovie(&name);
                return;
            }
        }
        else
        {
            return;
        }
    }
    Finish();
}

// FUNCTION: 0x006DC320
GameModeMovie::~GameModeMovie()
{
}

// FUNCTION: 0x006DC3A0
bool GameModeMovie::IsFinished()
{
    return playing == false;
}

// FUNCTION: 0x006DC3E0
Messages::ClassInfo *GameModeMovie::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006DC410
int GameModeMovie::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeMovie::RegisterMessageHandlers();
    }
} // HACK(0x006DC410): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x006DC480
GameModeMovie::GameModeMovie(const GameModeMovie &other)
    : GameMode(other), playing(other.playing), movieQueue(other.movieQueue)
{
    returnToStartMenu = other.returnToStartMenu;
    disabled = other.disabled;
}

// FUNCTION: 0x006DC530
SmartData::SmartObject *GameModeMovie::Clone()
{
    return new GameModeMovie(*this);
}

// FUNCTION: 0x006DC5A0
GameModeMovie::GameModeMovie(GameModeController *controller, CameraRig *camera)
    : GameMode(reinterpret_cast<int>(controller), camera), playing(false), movieQueue(0)
{
    returnToStartMenu = false;
    disabled = false;
    disablesSaving = 1;
    enablesSaving = 0;
    modeNumber = 10;
    disabled = g_ClientOptions->debugOptions.disableMovies.Get();
}

// FUNCTION: 0x006DC660
void GameModeMovie::QueueMovie(ECBase::ECString *name)
{
    if (name->size() > 0u)
    {
        movieQueue.push_back(*name);
    }
}

// FUNCTION: 0x006DC680
void GameModeMovie::PlayMovie(ECBase::ECString *name)
{
    if (!disabled)
    {
        if (name->size() > 0u)
        {
            QueueMovie(name);
        }
        g_clientExoApp->gameModeController->SetGameMode(10, 0, 0);
        PlayMovieDuckCue(L"audio_categories/ducking/OnMovie");
        playing = true;
    }
}

// FUNCTION: 0x006DC730
unsigned char GameModeMovie::PlayStartupMovies()
{
    CClientOptions *options = g_ClientOptions;
    const bool skip = options->disableIntroMovies.Get() || EclipseGame::Get()->f209 != 0;
    if (!disabled && !skip && EclipseGame::Get()->f259 == 0)
    {
        const unsigned count = options->startupMovies.size();
        for (unsigned index = 0; index < count; ++index)
        {
            ECBase::ECString *name = &options->GetStartupMovie(index);
            if (name->size() > 0u)
            {
                QueueMovie(name);
            }
        }
        if (movieQueue.size() != 0)
        {
            returnToStartMenu = true;
            PlayMovie(const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(ECBase::ECString())));
            return 1;
        }
    }
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModeMovie::RunsWorld()
{
    return 0;
}
