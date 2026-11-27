#include "GameModeMovie.h"
#include "InputModes.h"
#include "GameMode.h"
#include "Stub.h"
#include "MessageRegistry.h"
#include "SkipMovieMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include <string>
#include <vector>
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECResMan/ResMan.h"
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"

#define HasMember(arg) HasMember(arg); static const int hasMemberDefault

#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdDefault

#undef GetMemberId

#undef HasMember

#undef GetClassInfo

#undef RegisterClass

__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}

class ClientOptions {
public:
    int pad0[0x540 / 4];
    Stub options540;
};

extern ClientOptions* g_ClientOptions;

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeMovie, SkipMovieMessage, &GameModeMovie::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeMovie::*Callback)(const SkipMovieMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GameModeMovie::HandleMessage_SkipMovieMessage;
}

namespace std {
template<> vector<wstring>::~vector();
}


namespace SmartData {
class IAttribute;
}


class AttrBase2 {
public:
    virtual ~AttrBase2();
};

namespace ECResMan {
ResMan* __cdecl Manager();
}


class GfxObj {
public:
    virtual void vf0();
    virtual bool vf1(ECBase::ECString* name, int flag);
};

extern Eclipse::IGraphicsInternal* g_graphics;

// From src/GameModes/0x006DBDA0_GameModeMovie_Enter.cpp
// FUNCTION: 0x006DBDA0
void GameModeMovie::Enter()
{
    GameMode::Enter();
    ActivateInputMode(0, L"GameModeMovie");
}

// FUNCTION: 0x006DBEF0
bool GameModeMovie::StartMovie(ECBase::ECString* name)
{
    if (g_graphics->GetMoviePlayer() != 0) {
        ECBase::ECString local(*name);
        if ((int)name->find(L':', 0) >= 0 || ECResMan::Manager()->ResolveFilePath(&local)) {
            GfxObj* obj = (GfxObj*)g_graphics->GetMoviePlayer();
            return obj->vf1(&local, 0);
        }
        return false;
    }
    return false;
}

// From src/GameModes/0x006DC130_GameModeMovie_HandleMessage_SkipMovieMessage.cpp
// FUNCTION: 0x006DC130
bool GameModeMovie::HandleMessage_SkipMovieMessage(const ::SkipMovieMessage& messageRef)
{
    void* msg = (void*)&messageRef;
    if (g_ClientOptions->options540.GetByte_0xC() == 0) {
        Finish();
    }
    return true;
}

// From src/GameModes/0x006DC160_GameModeMovie_RegisterHandler_SkipMovieMessage.cpp
// FUNCTION: 0x006DC160
void GameModeMovie::RegisterHandler_SkipMovieMessage()
{
    Handler* h = new Handler();
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0) {
        SkipMovieMessage::GetType::s_guard = SkipMovieMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SkipMovieMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SkipMovieMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x006DC1F0_GameModeMovie_RegisterMessageHandlers.cpp
// FUNCTION: 0x006DC1F0
void GameModeMovie::RegisterMessageHandlers()
{
    GameModeMovie* self = (GameModeMovie*)MessageRegistry::Get();
    self->RegisterHandler_SkipMovieMessage();
}

// From src/GameModes/0x006DC320_GameModeMovie_GameModeMovie.cpp
// FUNCTION: 0x006DC320
GameModeMovie::~GameModeMovie()
{
}

// From src/GameModes/0x006DC3A0_GameModeMovie_IsFinished.cpp
// FUNCTION: 0x006DC3A0
bool GameModeMovie::IsFinished()
{
    return playing == false;
}

// From src/GameModes/0x006DC3E0_GameModeMovie_GetClassInfo.cpp
// FUNCTION: 0x006DC3E0
Messages::ClassInfo* GameModeMovie::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x006DC480_GameModeMovie_GameModeMovie_constGameModeMovie.cpp
// FUNCTION: 0x006DC480
GameModeMovie::GameModeMovie(const GameModeMovie& other)
    : GameMode(other), playing(other.playing), movieQueue(other.movieQueue)
{
    returnToStartMenu = other.returnToStartMenu;
    disabled = other.disabled;
}

// From src/GameModes/0x006DC530_GameModeMovie_Clone.cpp
// FUNCTION: 0x006DC530
SmartData::SmartObject* GameModeMovie::Clone()
{
    return new GameModeMovie(*this);
}
