#include <GameModeExplore.h>
#include "GameModeExplore.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "TargetIterator.h"  // verified class header (tools/adopt.py)
#include "AreaObjectsIterator.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Input.h"
#include "PlayerSteering.h"  // verified class header (tools/adopt.py)
#include "FocusCameraOnObject.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern unsigned char g_objectGlowEnabled;
extern unsigned int g_selectedTarget;

class FloatyLayer {
public:
    static FloatyLayer* Get();
    int pad0[5];
    unsigned char pad14;
    unsigned char unk15;
};

// The game exports a distinct, out-of-line wide-string ABI. Do not bind
// that class name to the toolchain's basic_string typedef.
// In this binary these two slots have IAttribute default implementations.
// Retain the interface signatures and slot order, but bind their '= 0'
// initializers to class constants instead of marking the functions pure.
#define HasMember(id) HasMember(id); static const bool HasMemberIsPure
#define GetMemberId(name) GetMemberId(name); static const bool GetMemberIdIsPure
#undef GetMemberId
#undef HasMember

// These independently verified headers describe alternative views of the
// receiver/observer interfaces. Keep their overlapping helper names distinct.

namespace ECBase {
template<class K> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}


typedef ECBase::ECString ExploreName;
struct AttrVtbl {
    void* s0;
    void* s1;
    void* s2;
    void* s3;
    void (__thiscall* RemoveMember)(void* self, unsigned int key);
    void* s5;
    unsigned int (__thiscall* GetMemberId)(void* self, void* name);
};
// Members and token objects removed by name: the name is the caller's temporary.
static __forceinline void RemoveNamedMember(void* attr, const ExploreName& name)
{
    AttrVtbl* v = *(AttrVtbl**)attr;
    v->RemoveMember(attr, v->GetMemberId(attr, (void*)&name));
}
static __forceinline void ClearToken(const ExploreName& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(((SmartData::IAttribute*)&tm->tokens)->GetMemberId((void*)&name));
}

class CameraControllerExplore {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual bool IsTacticalCamera();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CCCreature {
public:
    void HandleMessage_SetQuickslotMessage(void* message);
};

class ControlledCreature {
public:
    int pad0[0x764 / 4];
    PlayerSteering* steering;
};

void* __cdecl GetControlledCreature();

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, FocusCameraOnObject, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const FocusCameraOnObject&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_FocusCameraOnObject);
}

// From src/GameModes/0x0070AB20_GameModeExplore_AimRingEffect.cpp
// FUNCTION: 0x0070AB20
int __stdcall GameModeExplore::AimRingEffect(int param_1, char param_2)
{
    switch (param_1) {
    case 1:
        return (param_2 != 0) * 2 + 0x7541;
    case 2:
        return 0x7542;
    default:
        return 0x7541;
    }
}

// From src/GameModes/0x0070B4B0_GameModeExplore_GetClassInfo.cpp
// FUNCTION: 0x0070B4B0
Messages::ClassInfo* GameModeExplore::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x0070C020_GameModeExplore_UpdatePartyFollowers.cpp
// FUNCTION: 0x0070C020
void GameModeExplore::UpdatePartyFollowers()
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->RefreshMembers();
    }
}

// From src/GameModes/0x0070D680_GameModeExplore_HandleMessage_ActivateAnalogTargetModeMessage.cpp
// FUNCTION: 0x0070D680
bool GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage(const ::ActivateAnalogTargetModeMessage& messageRef)
{
    void* message = (void*)&messageRef;
    SelectTarget(GetTargetingStartObjectId());
    return true;
}

// From src/GameModes/0x0070D6A0_GameModeExplore_HandleMessage_EnableObjectGlowMessage.cpp
// FUNCTION: 0x0070D6A0
bool GameModeExplore::HandleMessage_EnableObjectGlowMessage(const ::EnableObjectGlowMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_objectGlowEnabled = 1;
    RefreshObjectGlow();
    return true;
}

// From src/GameModes/0x0070D6C0_GameModeExplore_HandleMessage_DisableObjectGlowMessage.cpp
// FUNCTION: 0x0070D6C0
bool GameModeExplore::HandleMessage_DisableObjectGlowMessage(const ::DisableObjectGlowMessage& messageRef)
{
    void* message = (void*)&messageRef;
    g_objectGlowEnabled = 0;
    RefreshObjectGlow();
    return true;
}

// From src/GameModes/0x0070E7B0_GameModeExplore_Clone.cpp
// FUNCTION: 0x0070E7B0
SmartData::SmartObject* GameModeExplore::Clone()
{
    return new GameModeExplore(*this);
}

// From src/GameModes/0x0070EF10_GameModeExplore_HandleMessage_TeleportPlayerMessage.cpp
// FUNCTION: 0x0070EF10
bool GameModeExplore::HandleMessage_TeleportPlayerMessage(const ::TeleportPlayerMessage& messageRef)
{
    void* message = (void*)&messageRef;
    TeleportPlayerToCursor();
    return true;
}

// From src/GameModes/0x0070F090_GameModeExplore_AimObjectValid.cpp
// FUNCTION: 0x0070F090
bool GameModeExplore::AimObjectValid(unsigned int id, unsigned int arg)
{
    return ValidTarget(g_clientExoApp->GetObjectById(id), arg);
}

// From src/GameModes/0x0070F400_GameModeExplore_HandleMessage_SelectNextHostileTargetMessage.cpp
// FUNCTION: 0x0070F400
bool GameModeExplore::HandleMessage_SelectNextHostileTargetMessage(const ::SelectNextHostileTargetMessage& messageRef)
{
    void* message = (void*)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int t = ((TargetIterator*)&it)->StepSortedTarget(1);
    SelectTarget(t);
    return true;
}

// From src/GameModes/0x0070F480_GameModeExplore_HandleMessage_SelectPreviousHostileTargetMessage.cpp
// FUNCTION: 0x0070F480
bool GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage(const ::SelectPreviousHostileTargetMessage& messageRef)
{
    void* message = (void*)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void*)IsHostileTargetCandidate);
    int target = it.StepSortedTarget(-1);
    SelectTarget(target);
    return true;
}

// From src/GameModes/0x007136D0_GameModeExplore_RegisterMessageHandlers.cpp
// FUNCTION: 0x007136D0
void GameModeExplore::RegisterMessageHandlers()
{
    GameModeExplore* self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_FocusCameraOnObject();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnPlayerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnTargetUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnSelectedTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformUseObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CancelAbilityTargetingMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformDefaultActionOnTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextHostileTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousHostileTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextUsableObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousUsableObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCreatureTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCreatureTargetMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ShowAllFloatiesMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_HideAllFloatiesMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomInMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomOutMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_PreMoveCharacterToLocationMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_MoveCharacterToLocationMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleTacticalCameraMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_TeleportPlayerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SelectHostileUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnMainPartyMemberMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectUnderCursorMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_SetQuickslotMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ActivateLinearTargetModeMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_ActivateAnalogTargetModeMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_EnableObjectGlowMessage();
    self = (GameModeExplore*)MessageRegistry::Get();
    self->RegisterHandler_DisableObjectGlowMessage();
}

// From src/GameModes/0x0070AAD0_GameModeExplore_HandleMessage_ShowAllFloatiesMessage.cpp
// FUNCTION: 0x0070AAD0
bool GameModeExplore::HandleMessage_ShowAllFloatiesMessage(const ::ShowAllFloatiesMessage& messageRef)
{
    void* message = (void*)&messageRef;
    FloatyLayer* layer = FloatyLayer::Get();
    layer->unk15 = 0;
    return true;
}

// From src/GameModes/0x0070B280_GameModeExplore_GameModeExplore.cpp
// FUNCTION: 0x0070B280
GameModeExplore::~GameModeExplore()
{
    RemoveNamedMember((char*)this + 0x1c, L"GUITargetedPlayer");
    RemoveNamedMember((char*)this + 0x1c, L"InTargetingMode");
    RemoveNamedMember((char*)this + 0x1c, L"TargetRadius");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosX");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosY");
    RemoveNamedMember((char*)this + 0x1c, L"PendingTargetID");
    ClearToken(L"GameModeExplore");
}

// From src/GameModes/0x0070B540_GameModeExplore_ShouldShowSelectionRings.cpp
// FUNCTION: 0x0070B540
int GameModeExplore::ShouldShowSelectionRings()
{
    if (modeNumber != 1) {
        if (!g_clientExoApp->gameModeController->cameraController->IsTacticalCamera()) {
            int key = 0x3a;
            if (!Input::Get()->IsDown(&key))
                return 0;
        }
    }
    return 1;
}

// From src/GameModes/0x0070BE30_GameModeExplore_HandleMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070BE30
bool GameModeExplore::HandleMessage_SetQuickslotMessage(const ::SetQuickslotMessage& messageRef)
{
    void* message = (void*)&messageRef;
    int* msg = (int*)message;
    CCCreature* creature = g_clientExoApp->GetCreatureById(msg[1]);
    if (creature != 0) {
        creature->HandleMessage_SetQuickslotMessage(message);
    }
    return true;
}

// From src/GameModes/0x0070BE60_GameModeExplore_UpdatePlayerSteering.cpp
// FUNCTION: 0x0070BE60
void GameModeExplore::UpdatePlayerSteering(float dt)
{
    ControlledCreature* creature = (ControlledCreature*)GetControlledCreature();
    if (creature) {
        creature->steering->Update(dt);
    }
}

// From src/GameModes/0x0070D9A0_GameModeExplore_RegisterHandler_FocusCameraOnObject.cpp
// FUNCTION: 0x0070D9A0
void GameModeExplore::RegisterHandler_FocusCameraOnObject()
{
    Handler* h = new Handler();
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0) {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        FocusCameraOnObject::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&FocusCameraOnObject::s_classInfo, (unsigned int)h);
}
