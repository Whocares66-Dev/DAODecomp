#include "GameMode.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "Stub.h"
#include "NextPageMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PrevPageMessage.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "CameraRig.h"
#include "GameModeController.h"
#include "LodManager.h"

class AcceptDataTarget {
public:
    virtual void Accept();
};

extern LodManager g_lodManager;

extern float DAT_00ae72f8;

extern float DAT_00b0eb3c;

int Stub_ReturnTrue_4();

inline Messages::Private::MessageHandler::MessageHandler() {}

class GameModeController;


// From src/GameModes/0x0064CAF0_GameMode_StaticClassInfo.cpp
// FUNCTION: 0x0064CAF0
Messages::ClassInfo* GameMode::StaticClassInfo() throw()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// From src/GameModes/0x0064D250_GameMode_GetLoadKind.cpp
// FUNCTION: 0x0064D250
unsigned short GameMode::GetLoadKind()
{
    return 0;
}

// From src/GameModes/0x0064D2E0_GameMode_GetClassInfo.cpp
// FUNCTION: 0x0064D2E0
Messages::ClassInfo* GameMode::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}

// From src/GameModes/0x0064D3A0_GameMode_Clone.cpp
// FUNCTION: 0x0064D3A0
SmartData::SmartObject* GameMode::Clone()
{
    return new GameMode(*this);
}

// From src/GameModes/0x00694280_GameMode_GameMode.cpp
// FUNCTION: 0x00694280
GameMode::~GameMode() {}

// From src/GameModes/0x006942A0_GameMode_AcceptData.cpp
// FUNCTION: 0x006942A0
bool GameMode::AcceptData(void* data)
{
    if (data != 0) {
        static_cast<AcceptDataTarget*>(data)->Accept();
    }
    return true;
}

// From src/GameModes/0x006942C0_GameMode_UpdateCamera.cpp
// FUNCTION: 0x006942C0
void GameMode::UpdateCamera(float dt)
{
    if (cameraRig != 0) {
        cameraRig->Update(dt);
    }
}

// From src/GameModes/0x006942E0_GameMode_SetLodBandEdges.cpp
// FUNCTION: 0x006942E0
void GameMode::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, DAT_00ae72f8, DAT_00ae72f8);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, DAT_00b0eb3c, DAT_00ae72f8);
    g_lodManager.skipDistanceScale = false;
}

// From src/GameModes/0x006946E0_GameMode_OnPausedChanged.cpp
// FUNCTION: 0x006946E0
void GameMode::OnPausedChanged(bool paused)
{
    if (!paused) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            if (g_clientExoApp->GetModule()->field_0x498 != 0) {
                ((Stub*)g_clientExoApp->GetModule()->field_0x498)->ClearByte_0x84();
            }
        }
    }
}

// From src/GameModes/0x006949E0_GameMode_RegisterHandler_NextPageMessage.cpp
// FUNCTION: 0x006949E0
void GameMode::RegisterHandler_NextPageMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, NextPageMessage, &GameMode::HandleMessage> Handler;
    Handler* h = (Handler*)::operator new(sizeof(Handler));
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct HandlerTarget { void* fn; int adj; } v;
        v.fn = (void*)Stub_ReturnTrue_4;
        v.adj = 0;
        *(HandlerTarget*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((NextPageMessage::GetType::s_guard & 1) == 0) {
        NextPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        NextPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameMode::StaticClassInfo(), (unsigned int*)&NextPageMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00694A60_GameMode_RegisterHandler_PrevPageMessage.cpp
// FUNCTION: 0x00694A60
void GameMode::RegisterHandler_PrevPageMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, PrevPageMessage, &GameMode::HandleMessage> Handler;
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct TargetValue { void* fn; int adj; } v;
        v.fn = (void*)Stub_ReturnTrue_4;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((PrevPageMessage::GetType::s_guard & 1) == 0) {
        PrevPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PrevPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameMode::StaticClassInfo(), (unsigned int*)&PrevPageMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00694C20_GameMode_RegisterMessageHandlers.cpp
// FUNCTION: 0x00694C20
void GameMode::RegisterMessageHandlers()
{
    GameMode* self = (GameMode*)MessageRegistry::Get();
    self->RegisterHandler_NextPageMessage();
    self = (GameMode*)MessageRegistry::Get();
    self->RegisterHandler_PrevPageMessage();
}

// From src/GameModes/0x007183A0_GameMode_HandleMessage_ShowPartyPickerMessage.cpp
// FUNCTION: 0x007183A0
bool GameMode::HandleMessage_ShowPartyPickerMessage(void* message)
{
    g_clientExoApp->gameModeController->SetGameMode(0xc, 0, 0);
    return true;
}
