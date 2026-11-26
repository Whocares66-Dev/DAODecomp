#include "GameModePregame.h"
#include "MessageRegistry.h"
#include "ShowCreditsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <string>
#include <vector>
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Messages/Observable.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "RefreshCreditEntriesMessage.h"
#include "CClientOptions.h"

extern CClientOptions* g_ClientOptions;

__forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

class AcceptDataSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Query();
};

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, ShowCreditsMessage,
    &GameModePregame::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModePregame::*Callback)(const ShowCreditsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePregame::HandleMessage_ShowCreditsMessage);
}

// From src/GameModes/0x0064CA30_GameModePregame_AcceptData.cpp

// FUNCTION: 0x0064CA30
bool GameModePregame::AcceptData(void* data)
{
    AcceptDataSource* src = static_cast<AcceptDataSource*>(data);
    int r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    field88 = *(int*)(r + 8);
    field84 = *(int*)(r + 4);
    return true;
}

// From src/GameModes/0x0064D0F0_GameModePregame_RegisterHandler_ShowCreditsMessage.cpp
// FUNCTION: 0x0064D0F0
void GameModePregame::RegisterHandler_ShowCreditsMessage()
{
    Handler* h = new Handler();
    if ((ShowCreditsMessage::GetType::s_guard & 1) == 0) {
        ShowCreditsMessage::GetType::s_guard = ShowCreditsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCreditsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ShowCreditsMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0064D1B0_GameModePregame_GameModePregame.cpp
// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame() { }

// From src/GameModes/0x0064D370_GameModePregame_GetClassInfo.cpp
// FUNCTION: 0x0064D370
Messages::ClassInfo* GameModePregame::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x0064D450_GameModePregame_GameModePregame_constGameModePregame.cpp
// FUNCTION: 0x0064D450
GameModePregame::GameModePregame(const GameModePregame& other)
    : GameMode(other)
    , field84(other.field84)
    , field88(other.field88)
    , member8C(other.member8C)
    , member9C(other.member9C)
    , memberB8(other.memberB8)
{
}

// From src/GameModes/0x0064D730_GameModePregame_Clone.cpp
// FUNCTION: 0x0064D730
SmartData::SmartObject* GameModePregame::Clone()
{
    return new GameModePregame(*this);
}

// From src/GameModes/0x0064DB30_GameModePregame_RegisterMessageHandlers.cpp
// FUNCTION: 0x0064DB30
void GameModePregame::RegisterMessageHandlers()
{
    GameModePregame* self = (GameModePregame*)MessageRegistry::Get();
    self->RegisterHandler_RefreshCreditEntriesMessage();
    self = (GameModePregame*)MessageRegistry::Get();
    self->RegisterHandler_ShowCreditsMessage();
}

// From src/GameModes/0x0064DAA0_GameModePregame_RegisterHandler_RefreshCreditEntriesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePregame, RefreshCreditEntriesMessage,
    &GameModePregame::HandleMessage>
    Handler_0x0064DAA0;
template <> inline Handler_0x0064DAA0::MemberFunctionMessageHandler()
{
    typedef bool (GameModePregame::*Callback)(const RefreshCreditEntriesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePregame::HandleMessage_RefreshCreditEntriesMessage);
}

// FUNCTION: 0x0064DAA0
void GameModePregame::RegisterHandler_RefreshCreditEntriesMessage()
{
    Handler_0x0064DAA0* h = new Handler_0x0064DAA0();
    if ((RefreshCreditEntriesMessage::GetType::s_guard & 1) == 0) {
        RefreshCreditEntriesMessage::GetType::s_guard = RefreshCreditEntriesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshCreditEntriesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&RefreshCreditEntriesMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0064CD70_GameModePregame_MakeCreditsFileName.cpp
// FUNCTION: 0x0064CD70
ECBase::ECString __cdecl GameModePregame::MakeCreditsFileName(const ECBase::ECString& name)
{
    ECBase::ECString lang(L"");
    if (g_ClientOptions != 0) {
        lang = *g_ClientOptions->attr118.Get();
    }
    ECBase::ECString lower = name.ToLowerAscii();
    ReplaceAllStr(lower, L" ", L"");
    ECBase::ECString result = lower + L"_" + lang + L".cre";
    return result;
}
