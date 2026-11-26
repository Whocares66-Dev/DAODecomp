#include "GameModeDead.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "GameMode.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observable.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#define HasMember(parameter) HasMember(parameter); static const int hasMemberPureSpecifier
#define GetMemberId(parameter) GetMemberId(parameter); static const int getMemberIdPureSpecifier
#include <vector>
#include "MessageRegistry.h"
#include "DeathResurrectPartyMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

class Attr1 {
public:
    virtual void FindMember();
};

class Attr2 {
public:
    virtual void* GetOwner();
};

class Attribute : public Attr1, public Attr2 {
public:
    virtual void FindMember();
    virtual void* GetOwner();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeDead, DeathResurrectPartyMessage, &GameModeDead::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeDead::*Callback)(const DeathResurrectPartyMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeDead::HandleMessage_DeathResurrectPartyMessage);
}


// From src/GameModes/0x0076DFE0_GameModeDead_GameModeDead.cpp
// FUNCTION: 0x0076DFE0
GameModeDead::~GameModeDead() {}

// From src/GameModes/0x0076E050_GameModeDead_GetClassInfo.cpp
// FUNCTION: 0x0076E050
Messages::ClassInfo* GameModeDead::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x0076E0A0_GameModeDead_GameModeDead.cpp
// FUNCTION: 0x0076E0A0
GameModeDead::GameModeDead(int a, int b) : GameMode(a, (void*)b)
{
    modeNumber = 2;
    disablesSaving = true;
    enablesSaving = false;
}

// From src/GameModes/0x0076E380_GameModeDead_Clone.cpp
// FUNCTION: 0x0076E380
SmartData::SmartObject* GameModeDead::Clone()
{
    return new GameModeDead(*this);
}

// From src/GameModes/0x0076E4C0_GameModeDead_RegisterHandler_DeathResurrectPartyMessage.cpp
// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    Handler* h = new Handler();
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0) {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DeathResurrectPartyMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0076E550_GameModeDead_RegisterMessageHandlers.cpp
// FUNCTION: 0x0076E550
void GameModeDead::RegisterMessageHandlers()
{
    GameModeDead* self = (GameModeDead*)MessageRegistry::Get();
    self->RegisterHandler_DeathResurrectPartyMessage();
}
