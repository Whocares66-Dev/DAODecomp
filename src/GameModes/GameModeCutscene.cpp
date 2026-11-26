#include "GameModeCutscene.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "MessageRegistry.h"
#include "SkipCutsceneMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "CutscenePlayer.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "LodManager.h"

class CutscenePlayer;

class AcceptDataSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Query();
};

extern LodManager g_lodManager;

extern float DAT_00ae72f8;

extern float DAT_00b0e6b0;

extern float DAT_00b0e6b4;

namespace ECBase {
class ECString;
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage, &GameModeCutscene::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeCutscene::*Callback)(const SkipCutsceneMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeCutscene::HandleMessage_SkipCutsceneMessage);
}


// From src/GameModes/0x00691D20_GameModeCutscene_AcceptData.cpp
// FUNCTION: 0x00691D20
bool GameModeCutscene::AcceptData(void* data)
{
    AcceptDataSource* src = static_cast<AcceptDataSource*>(data);
    int r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    CutscenePlayer* p = *(CutscenePlayer**)(r + 4);
    pendingPlayer = p;
    if (p == 0) return false;
    return true;
}

// From src/GameModes/0x00691E70_GameModeCutscene_SetLodBandEdges.cpp
// FUNCTION: 0x00691E70
void GameModeCutscene::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, DAT_00b0e6b4, DAT_00ae72f8);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, DAT_00b0e6b0, DAT_00ae72f8);
    g_lodManager.skipDistanceScale = false;
}

// From src/GameModes/0x00691EE0_GameModeCutscene_HasActor.cpp
// FUNCTION: 0x00691EE0
int GameModeCutscene::HasActor(unsigned int objectId)
{
    CutscenePlayer* p = player;
    if (p != 0) {
        if (p->IsObjectBound(objectId)) {
            return 1;
        }
    }
    return 0;
}

// From src/GameModes/0x00692250_GameModeCutscene_GameModeCutscene.cpp
// FUNCTION: 0x00692250
GameModeCutscene::~GameModeCutscene()
{
}

// From src/GameModes/0x00692310_GameModeCutscene_GetClassInfo.cpp
// FUNCTION: 0x00692310
Messages::ClassInfo* GameModeCutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x00692720_GameModeCutscene_RegisterHandler_SkipCutsceneMessage.cpp
// FUNCTION: 0x00692720
void GameModeCutscene::RegisterHandler_SkipCutsceneMessage()
{
    Handler* h = new Handler();
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0) {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SkipCutsceneMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00692D90_GameModeCutscene_RegisterMessageHandlers.cpp
// FUNCTION: 0x00692D90
void GameModeCutscene::RegisterMessageHandlers()
{
    GameModeCutscene* self = (GameModeCutscene*)MessageRegistry::Get();
    self->RegisterHandler_SkipCutsceneMessage();
}
