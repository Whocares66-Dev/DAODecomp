#include "GameModeGUI.h"
#include "WorldMap.h"
#include "CClientExoApp.h"
#include "GameMode.h"
#include "GiftItemMessage.h"  // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "MessageRegistry.h"
#include "FindAbilityChainsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

class AIMaster {
public:
    void DeliverNow(unsigned int hero, unsigned int a, int b, void* ev);
    void Update(unsigned char param_1);
};




class CDataArrays {
public:
    void SetObject(int index, unsigned int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int pad0[8];
    int type;      // +0x20
    unsigned int target; // +0x24
    int pad1[0x28 / 4];
};

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage, &GameModeGUI::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeGUI::*Callback)(const FindAbilityChainsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_FindAbilityChainsMessage);
}

// From src/GameModes/0x007180E0_GameModeGUI_HandleMessage_AreaTransitionMessage.cpp
// FUNCTION: 0x007180E0
bool GameModeGUI::HandleMessage_AreaTransitionMessage(const ::AreaTransitionMessage& messageRef)
{
    char* msg = (char*)&messageRef;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->BeginTravelFromAreaTransition(msg + 4, *(int*)(msg + 0x20));
    }
    return true;
}

// From src/GameModes/0x00718700_GameModeGUI_GetClassInfo.cpp
// FUNCTION: 0x00718700
Messages::ClassInfo* GameModeGUI::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x00718DC0_GameModeGUI_Clone.cpp
// FUNCTION: 0x00718DC0
SmartData::SmartObject* GameModeGUI::Clone()
{
    return new GameModeGUI(*this);
}

// From src/GameModes/0x00718210_GameModeGUI_HandleMessage_GiftItemMessage.cpp
// FUNCTION: 0x00718210
bool GameModeGUI::HandleMessage_GiftItemMessage(const ::GiftItemMessage& messageRef)
{
    void* message = (void*)&messageRef;
    GiftItemMessage* msg = (GiftItemMessage*)message;
    unsigned int hero = g_clientExoApp->GetParty()->GetHero();
    CScriptEvent* ev = new CScriptEvent();
    ev->target = hero;
    ev->SetObject(0, msg->field8);
    ev->type = 0x52;
    g_clientExoApp->aiMaster->DeliverNow(hero, msg->field4, 10, ev);
    g_clientExoApp->aiMaster->Update(0);
    return true;
}

// From src/GameModes/0x007189D0_GameModeGUI_RegisterHandler_FindAbilityChainsMessage.cpp
// FUNCTION: 0x007189D0
void GameModeGUI::RegisterHandler_FindAbilityChainsMessage()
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
