#include "GameModeCharGen.h"
#include "CClientExoApp.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"
#include <hash_map>
#define HasMember(parameters) HasMember(parameters); static const int hasMemberPureSpecifier
#define GetMemberId(parameters) GetMemberId(parameters); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "MessageRegistry.h"
#include "FindAbilityChainsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

class MessageObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* message);
};

namespace SmartData {
class IAttribute;
}

class AttrBase2 {
public:
    virtual void* GetOwner2();
};

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

struct FindAbilityMessage {
    int pad0;
    unsigned int creatureId;   // +4
    int a;                     // +8
    int b;                     // +0xc
};

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, FindAbilityChainsMessage, &GameModeCharGen::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeCharGen::*Callback)(const FindAbilityChainsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeCharGen::HandleMessage_FindAbilityChainsMessage);
}


// From src/GameModes/0x006400C0_GameModeCharGen_HandleMessage_ExitToStartMenuMessage.cpp
// FUNCTION: 0x006400C0
bool GameModeCharGen::HandleMessage_ExitToStartMenuMessage(const ::ExitToStartMenuMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}

// From src/GameModes/0x00719200_GameModeCharGen_GameModeCharGen.cpp
// FUNCTION: 0x00719200
GameModeCharGen::GameModeCharGen(int a, int b)
    : GameMode(a, (void*)b)
{
    levelUp = false;
    wasPaused = false;
    finished = false;
    modeNumber = 0xb;
}

// From src/GameModes/0x00719260_GameModeCharGen_IsInterruptible.cpp
// FUNCTION: 0x00719260
int GameModeCharGen::IsInterruptible()
{
    return finished == false;
}

// From src/GameModes/0x00719270_GameModeCharGen_GameModeCharGen.cpp
// FUNCTION: 0x00719270
GameModeCharGen::~GameModeCharGen() {}

// From src/GameModes/0x00719290_GameModeCharGen_SetFinished.cpp
// FUNCTION: 0x00719290
void GameModeCharGen::SetFinished()
{
    finished = true;
}

// From src/GameModes/0x00719310_GameModeCharGen_GetClassInfo.cpp
// FUNCTION: 0x00719310
Messages::ClassInfo* GameModeCharGen::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x00719340_GameModeCharGen_GameModeCharGen_constGameModeCharGen.cpp
// FUNCTION: 0x00719340
GameModeCharGen::GameModeCharGen(const GameModeCharGen& other)
    : GameMode(other)
{
    levelUp = other.levelUp;
    wasPaused = other.wasPaused;
    finished = other.finished;
}

// From src/GameModes/0x00719450_GameModeCharGen_HandleMessage_FindAbilityChainsMessage.cpp
// FUNCTION: 0x00719450
bool GameModeCharGen::HandleMessage_FindAbilityChainsMessage(void* message)
{
    FindAbilityMessage* msg = (FindAbilityMessage*)message;
    CCCreature* creature = g_clientExoApp->GetCreatureById(msg->creatureId);
    if (creature != 0) {
        creature->GetStats()->FindAbilityChains(msg->a, msg->b);
        return true;
    }
    return false;
}

// From src/GameModes/0x00719760_GameModeCharGen_RegisterHandler_FindAbilityChainsMessage.cpp
// FUNCTION: 0x00719760
void GameModeCharGen::RegisterHandler_FindAbilityChainsMessage()
{
    Handler* h = new Handler();
    if ((FindAbilityChainsMessage::GetType::s_guard & 1) == 0) {
        FindAbilityChainsMessage::GetType::s_guard = FindAbilityChainsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        FindAbilityChainsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&FindAbilityChainsMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00719910_GameModeCharGen_RegisterMessageHandlers.cpp
// FUNCTION: 0x00719910
void GameModeCharGen::RegisterMessageHandlers()
{
    GameModeCharGen* self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_FindAbilityChainsMessage();
    self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_ExitToStartMenuMessage();
    self = (GameModeCharGen*)MessageRegistry::Get();
    self->RegisterHandler_CharGenGoBackMessage();
}
