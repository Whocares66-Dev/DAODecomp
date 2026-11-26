#include <GameModeExplore.h>
#include "GameModeExplore.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "TargetIterator.h" // verified class header (tools/adopt.py)
#include "AreaObjectsIterator.h" // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "Input.h"
#include "PlayerSteering.h" // verified class header (tools/adopt.py)
#include "FocusCameraOnObject.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "PerformUseObjectMessage.h"
#include "ShowAllFloatiesMessage.h"
#include "HideAllFloatiesMessage.h"
#include "CameraZoomInMessage.h"
#include "CameraZoomOutMessage.h"
#include "PreMoveCharacterToLocationMessage.h"
#include "MoveCharacterToLocationMessage.h"
#include "ToggleRunWalkMessage.h"
#include "ToggleTacticalCameraMessage.h"
#include "SelectPartyMemberIndexMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "ShowPartyPickerMessage.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "CenterOnObjectMessage.h"
#include "SetQuickslotMessage.h"
#include "ActivateLinearTargetModeMessage.h"
#include "ActivateAnalogTargetModeMessage.h"
#include "EnableObjectGlowMessage.h"
#include "DisableObjectGlowMessage.h"
#include "SelectNextCreatureTargetMessage.h"
#include "SelectPreviousCreatureTargetMessage.h"
#include "TeleportPlayerMessage.h"
#include "SelectNextHostileTargetMessage.h"
#include "SelectPreviousHostileTargetMessage.h"
#include "SelectNextUsableObjectMessage.h"
#include "SelectPreviousUsableObjectMessage.h"
#include "PerformAbilityMessage.h"
#include "PerformAbilityOnPlayerMessage.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "PerformAbilityOnSelectedTargetMessage.h"
#include "CancelAbilityTargetingMessage.h"
#include "SelectHostileUnderCursorMessage.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
#include "PerformDefaultActionOnTargetMessage.h"
#include "PerformSecondaryActionOnTargetMessage.h"
#include "Stub.h"

class Base18
{
public:
    int x;
};

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

class Creature
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual int vf116();
    char pad0[0x4e4];
    Stub stub;
};

class ExploreTarget
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Creature* GetOwner();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        attr;
    unsigned char kind;
};

extern CClientExoApp* g_clientExoApp;

class GameObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void SetHighlighted(int highlighted);
};

extern CClientExoApp* g_clientExoApp;

extern unsigned char g_objectGlowEnabled;
extern unsigned int g_selectedTarget;

class FloatyLayer
{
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
#define HasMember(id)                                                                                                  \
    HasMember(id);                                                                                                     \
    static const bool HasMemberIsPure
#define GetMemberId(name)                                                                                              \
    GetMemberId(name);                                                                                                 \
    static const bool GetMemberIdIsPure
#undef GetMemberId
#undef HasMember

// These independently verified headers describe alternative views of the
// receiver/observer interfaces. Keep their overlapping helper names distinct.

namespace ECBase
{
template <class K> struct ECHashParams;
template <class K, class V, class P> class ECHashMap;
}

typedef ECBase::ECString ExploreName;
struct AttrVtbl {
    void* s0;
    void* s1;
    void* s2;
    void* s3;
    void(__thiscall* RemoveMember)(void* self, unsigned int key);
    void* s5;
    unsigned int(__thiscall* GetMemberId)(void* self, void* name);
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

class CameraControllerExplore
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual bool IsTacticalCamera();
};

class GameModeController
{
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CCCreature
{
public:
    void HandleMessage_SetQuickslotMessage(void* message);
};

class ControlledCreature
{
public:
    int pad0[0x764 / 4];
    PlayerSteering* steering;
};

void* __cdecl GetControlledCreature();

inline Messages::Private::MessageHandler::MessageHandler() { }
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, FocusCameraOnObject,
    &GameModeExplore::HandleMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const FocusCameraOnObject&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_FocusCameraOnObject);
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
bool GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage(
    const ::SelectPreviousHostileTargetMessage& messageRef)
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
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FocusCameraOnObject::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&FocusCameraOnObject::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DA30_GameModeExplore_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCharacterMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DA30;
template <> inline Handler_0x0070DA30::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DA30
void GameModeExplore::RegisterHandler_SelectNextCharacterMessage()
{
    Handler_0x0070DA30* h = new Handler_0x0070DA30();
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DAC0_GameModeExplore_RegisterHandler_SelectPreviousCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCharacterMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DAC0;
template <> inline Handler_0x0070DAC0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DAC0
void GameModeExplore::RegisterHandler_SelectPreviousCharacterMessage()
{
    Handler_0x0070DAC0* h = new Handler_0x0070DAC0();
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPreviousCharacterMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070DB50_GameModeExplore_RegisterHandler_PerformUseObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformUseObjectMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DB50;
template <> inline Handler_0x0070DB50::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformUseObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformUseObjectMessage);
}

// FUNCTION: 0x0070DB50
void GameModeExplore::RegisterHandler_PerformUseObjectMessage()
{
    Handler_0x0070DB50* h = new Handler_0x0070DB50();
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0) {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformUseObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PerformUseObjectMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DBE0_GameModeExplore_RegisterHandler_ShowAllFloatiesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DBE0;
template <> inline Handler_0x0070DBE0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ShowAllFloatiesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ShowAllFloatiesMessage);
}

// FUNCTION: 0x0070DBE0
void GameModeExplore::RegisterHandler_ShowAllFloatiesMessage()
{
    Handler_0x0070DBE0* h = new Handler_0x0070DBE0();
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ShowAllFloatiesMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DC70_GameModeExplore_RegisterHandler_HideAllFloatiesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, HideAllFloatiesMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DC70;
template <> inline Handler_0x0070DC70::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const HideAllFloatiesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_HideAllFloatiesMessage);
}

// FUNCTION: 0x0070DC70
void GameModeExplore::RegisterHandler_HideAllFloatiesMessage()
{
    Handler_0x0070DC70* h = new Handler_0x0070DC70();
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0) {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&HideAllFloatiesMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DD00_GameModeExplore_RegisterHandler_CameraZoomInMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomInMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DD00;
template <> inline Handler_0x0070DD00::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CameraZoomInMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CameraZoomInMessage);
}

// FUNCTION: 0x0070DD00
void GameModeExplore::RegisterHandler_CameraZoomInMessage()
{
    Handler_0x0070DD00* h = new Handler_0x0070DD00();
    if ((CameraZoomInMessage::GetType::s_guard & 1) == 0) {
        CameraZoomInMessage::GetType::s_guard = CameraZoomInMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomInMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CameraZoomInMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DD90_GameModeExplore_RegisterHandler_CameraZoomOutMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomOutMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DD90;
template <> inline Handler_0x0070DD90::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CameraZoomOutMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CameraZoomOutMessage);
}

// FUNCTION: 0x0070DD90
void GameModeExplore::RegisterHandler_CameraZoomOutMessage()
{
    Handler_0x0070DD90* h = new Handler_0x0070DD90();
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0) {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomOutMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&CameraZoomOutMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DE20_GameModeExplore_RegisterHandler_PreMoveCharacterToLocationMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PreMoveCharacterToLocationMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DE20;
template <> inline Handler_0x0070DE20::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PreMoveCharacterToLocationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DE20
void GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage()
{
    Handler_0x0070DE20* h = new Handler_0x0070DE20();
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        PreMoveCharacterToLocationMessage::GetType::s_guard = PreMoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PreMoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PreMoveCharacterToLocationMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070DEB0_GameModeExplore_RegisterHandler_MoveCharacterToLocationMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, MoveCharacterToLocationMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DEB0;
template <> inline Handler_0x0070DEB0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const MoveCharacterToLocationMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_MoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DEB0
void GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage()
{
    Handler_0x0070DEB0* h = new Handler_0x0070DEB0();
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0) {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&MoveCharacterToLocationMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070DF40_GameModeExplore_RegisterHandler_ToggleRunWalkMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleRunWalkMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DF40;
template <> inline Handler_0x0070DF40::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleRunWalkMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DF40
void GameModeExplore::RegisterHandler_ToggleRunWalkMessage()
{
    Handler_0x0070DF40* h = new Handler_0x0070DF40();
    if ((ToggleRunWalkMessage::GetType::s_guard & 1) == 0) {
        ToggleRunWalkMessage::GetType::s_guard = ToggleRunWalkMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleRunWalkMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070DFD0_GameModeExplore_RegisterHandler_ToggleTacticalCameraMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleTacticalCameraMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070DFD0;
template <> inline Handler_0x0070DFD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleTacticalCameraMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ToggleTacticalCameraMessage);
}

// FUNCTION: 0x0070DFD0
void GameModeExplore::RegisterHandler_ToggleTacticalCameraMessage()
{
    Handler_0x0070DFD0* h = new Handler_0x0070DFD0();
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0) {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleTacticalCameraMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleTacticalCameraMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E060_GameModeExplore_RegisterHandler_SelectPartyMemberIndexMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberIndexMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E060;
template <> inline Handler_0x0070E060::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPartyMemberIndexMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E060
void GameModeExplore::RegisterHandler_SelectPartyMemberIndexMessage()
{
    Handler_0x0070E060* h = new Handler_0x0070E060();
    if ((SelectPartyMemberIndexMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberIndexMessage::GetType::s_guard = SelectPartyMemberIndexMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPartyMemberIndexMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E0F0_GameModeExplore_RegisterHandler_ToggleFullPartySelectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleFullPartySelectMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E0F0;
template <> inline Handler_0x0070E0F0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleFullPartySelectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E0F0
void GameModeExplore::RegisterHandler_ToggleFullPartySelectMessage()
{
    Handler_0x0070E0F0* h = new Handler_0x0070E0F0();
    if ((ToggleFullPartySelectMessage::GetType::s_guard & 1) == 0) {
        ToggleFullPartySelectMessage::GetType::s_guard = ToggleFullPartySelectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleFullPartySelectMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E180_GameModeExplore_RegisterHandler_ToggleHoldPartyMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleHoldPartyMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E180;
template <> inline Handler_0x0070E180::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleHoldPartyMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E180
void GameModeExplore::RegisterHandler_ToggleHoldPartyMessage()
{
    Handler_0x0070E180* h = new Handler_0x0070E180();
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0) {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleHoldPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleHoldPartyMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070E210_GameModeExplore_RegisterHandler_SelectPartyMemberUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberUnderCursorMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E210;
template <> inline Handler_0x0070E210::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPartyMemberUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x0070E210
void GameModeExplore::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler_0x0070E210* h = new Handler_0x0070E210();
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard
            = SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPartyMemberUnderCursorMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E2A0_GameModeExplore_RegisterHandler_ShowPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowPartyPickerMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E2A0;
template <> inline Handler_0x0070E2A0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ShowPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameMode::HandleMessage_ShowPartyPickerMessage);
}

// FUNCTION: 0x0070E2A0
void GameModeExplore::RegisterHandler_ShowPartyPickerMessage()
{
    Handler_0x0070E2A0* h = new Handler_0x0070E2A0();
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ShowPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070E330_GameModeExplore_RegisterHandler_CenterOnMainPartyMemberMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnMainPartyMemberMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E330;
template <> inline Handler_0x0070E330::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnMainPartyMemberMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage);
}

// FUNCTION: 0x0070E330
void GameModeExplore::RegisterHandler_CenterOnMainPartyMemberMessage()
{
    Handler_0x0070E330* h = new Handler_0x0070E330();
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0) {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnMainPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CenterOnMainPartyMemberMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E3C0_GameModeExplore_RegisterHandler_CenterOnObjectUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectUnderCursorMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E3C0;
template <> inline Handler_0x0070E3C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage);
}

// FUNCTION: 0x0070E3C0
void GameModeExplore::RegisterHandler_CenterOnObjectUnderCursorMessage()
{
    Handler_0x0070E3C0* h = new Handler_0x0070E3C0();
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0) {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnObjectUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CenterOnObjectUnderCursorMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E450_GameModeExplore_RegisterHandler_CenterOnObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E450;
template <> inline Handler_0x0070E450::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectMessage);
}

// FUNCTION: 0x0070E450
void GameModeExplore::RegisterHandler_CenterOnObjectMessage()
{
    Handler_0x0070E450* h = new Handler_0x0070E450();
    if ((CenterOnObjectMessage::GetType::s_guard & 1) == 0) {
        CenterOnObjectMessage::GetType::s_guard = CenterOnObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&CenterOnObjectMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070E4E0_GameModeExplore_RegisterHandler_SetQuickslotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E4E0;
template <> inline Handler_0x0070E4E0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SetQuickslotMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SetQuickslotMessage);
}

// FUNCTION: 0x0070E4E0
void GameModeExplore::RegisterHandler_SetQuickslotMessage()
{
    Handler_0x0070E4E0* h = new Handler_0x0070E4E0();
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0) {
        SetQuickslotMessage::GetType::s_guard = SetQuickslotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SetQuickslotMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070E570_GameModeExplore_RegisterHandler_ActivateLinearTargetModeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateLinearTargetModeMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E570;
template <> inline Handler_0x0070E570::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ActivateLinearTargetModeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage);
}

// FUNCTION: 0x0070E570
void GameModeExplore::RegisterHandler_ActivateLinearTargetModeMessage()
{
    Handler_0x0070E570* h = new Handler_0x0070E570();
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateLinearTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ActivateLinearTargetModeMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E600_GameModeExplore_RegisterHandler_ActivateAnalogTargetModeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateAnalogTargetModeMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E600;
template <> inline Handler_0x0070E600::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ActivateAnalogTargetModeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage);
}

// FUNCTION: 0x0070E600
void GameModeExplore::RegisterHandler_ActivateAnalogTargetModeMessage()
{
    Handler_0x0070E600* h = new Handler_0x0070E600();
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateAnalogTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ActivateAnalogTargetModeMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070E690_GameModeExplore_RegisterHandler_EnableObjectGlowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, EnableObjectGlowMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E690;
template <> inline Handler_0x0070E690::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const EnableObjectGlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_EnableObjectGlowMessage);
}

// FUNCTION: 0x0070E690
void GameModeExplore::RegisterHandler_EnableObjectGlowMessage()
{
    Handler_0x0070E690* h = new Handler_0x0070E690();
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0) {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&EnableObjectGlowMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070E720_GameModeExplore_RegisterHandler_DisableObjectGlowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, DisableObjectGlowMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070E720;
template <> inline Handler_0x0070E720::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const DisableObjectGlowMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_DisableObjectGlowMessage);
}

// FUNCTION: 0x0070E720
void GameModeExplore::RegisterHandler_DisableObjectGlowMessage()
{
    Handler_0x0070E720* h = new Handler_0x0070E720();
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0) {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&DisableObjectGlowMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x0070F0C0_GameModeExplore_RegisterHandler_SelectNextCreatureTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCreatureTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070F0C0;
template <> inline Handler_0x0070F0C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextCreatureTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage);
}

// FUNCTION: 0x0070F0C0
void GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage()
{
    Handler_0x0070F0C0* h = new Handler_0x0070F0C0();
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextCreatureTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070F150_GameModeExplore_RegisterHandler_SelectPreviousCreatureTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCreatureTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070F150;
template <> inline Handler_0x0070F150::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCreatureTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage);
}

// FUNCTION: 0x0070F150
void GameModeExplore::RegisterHandler_SelectPreviousCreatureTargetMessage()
{
    Handler_0x0070F150* h = new Handler_0x0070F150();
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCreatureTargetMessage::GetType::s_guard
            = SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPreviousCreatureTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070F1E0_GameModeExplore_RegisterHandler_TeleportPlayerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, TeleportPlayerMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x0070F1E0;
template <> inline Handler_0x0070F1E0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const TeleportPlayerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_TeleportPlayerMessage);
}

// FUNCTION: 0x0070F1E0
void GameModeExplore::RegisterHandler_TeleportPlayerMessage()
{
    Handler_0x0070F1E0* h = new Handler_0x0070F1E0();
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0) {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        TeleportPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&TeleportPlayerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00710920_GameModeExplore_RegisterHandler_SelectNextHostileTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextHostileTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00710920;
template <> inline Handler_0x00710920::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextHostileTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextHostileTargetMessage);
}

// FUNCTION: 0x00710920
void GameModeExplore::RegisterHandler_SelectNextHostileTargetMessage()
{
    Handler_0x00710920* h = new Handler_0x00710920();
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextHostileTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x007109B0_GameModeExplore_RegisterHandler_SelectPreviousHostileTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousHostileTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x007109B0;
template <> inline Handler_0x007109B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousHostileTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage);
}

// FUNCTION: 0x007109B0
void GameModeExplore::RegisterHandler_SelectPreviousHostileTargetMessage()
{
    Handler_0x007109B0* h = new Handler_0x007109B0();
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPreviousHostileTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00710A40_GameModeExplore_RegisterHandler_SelectNextUsableObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextUsableObjectMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00710A40;
template <> inline Handler_0x00710A40::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextUsableObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextUsableObjectMessage);
}

// FUNCTION: 0x00710A40
void GameModeExplore::RegisterHandler_SelectNextUsableObjectMessage()
{
    Handler_0x00710A40* h = new Handler_0x00710A40();
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextUsableObjectMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00710AD0_GameModeExplore_RegisterHandler_SelectPreviousUsableObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousUsableObjectMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00710AD0;
template <> inline Handler_0x00710AD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousUsableObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage);
}

// FUNCTION: 0x00710AD0
void GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage()
{
    Handler_0x00710AD0* h = new Handler_0x00710AD0();
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectPreviousUsableObjectMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00711F10_GameModeExplore_RegisterHandler_PerformAbilityMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00711F10;
template <> inline Handler_0x00711F10::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityMessage);
}

// FUNCTION: 0x00711F10
void GameModeExplore::RegisterHandler_PerformAbilityMessage()
{
    Handler_0x00711F10* h = new Handler_0x00711F10();
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PerformAbilityMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00711FA0_GameModeExplore_RegisterHandler_PerformAbilityOnPlayerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnPlayerMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00711FA0;
template <> inline Handler_0x00711FA0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnPlayerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnPlayerMessage);
}

// FUNCTION: 0x00711FA0
void GameModeExplore::RegisterHandler_PerformAbilityOnPlayerMessage()
{
    Handler_0x00711FA0* h = new Handler_0x00711FA0();
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PerformAbilityOnPlayerMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00712030_GameModeExplore_RegisterHandler_PerformAbilityOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnTargetUnderCursorMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00712030;
template <> inline Handler_0x00712030::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnTargetUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00712030
void GameModeExplore::RegisterHandler_PerformAbilityOnTargetUnderCursorMessage()
{
    Handler_0x00712030* h = new Handler_0x00712030();
    if ((PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard
            = PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            (unsigned int*)&PerformAbilityOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x007120C0_GameModeExplore_RegisterHandler_PerformAbilityOnSelectedTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnSelectedTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x007120C0;
template <> inline Handler_0x007120C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnSelectedTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage);
}

// FUNCTION: 0x007120C0
void GameModeExplore::RegisterHandler_PerformAbilityOnSelectedTargetMessage()
{
    Handler_0x007120C0* h = new Handler_0x007120C0();
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard
            = PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnSelectedTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PerformAbilityOnSelectedTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00712150_GameModeExplore_RegisterHandler_CancelAbilityTargetingMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CancelAbilityTargetingMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00712150;
template <> inline Handler_0x00712150::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CancelAbilityTargetingMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CancelAbilityTargetingMessage);
}

// FUNCTION: 0x00712150
void GameModeExplore::RegisterHandler_CancelAbilityTargetingMessage()
{
    Handler_0x00712150* h = new Handler_0x00712150();
    if ((CancelAbilityTargetingMessage::GetType::s_guard & 1) == 0) {
        CancelAbilityTargetingMessage::GetType::s_guard = CancelAbilityTargetingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CancelAbilityTargetingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CancelAbilityTargetingMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00712F00_GameModeExplore_RegisterHandler_SelectHostileUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectHostileUnderCursorMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00712F00;
template <> inline Handler_0x00712F00::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectHostileUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage);
}

// FUNCTION: 0x00712F00
void GameModeExplore::RegisterHandler_SelectHostileUnderCursorMessage()
{
    Handler_0x00712F00* h = new Handler_0x00712F00();
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0) {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHostileUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectHostileUnderCursorMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00713490_GameModeExplore_RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformPrimaryActionOnTargetUnderCursorMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00713490;
template <> inline Handler_0x00713490::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformPrimaryActionOnTargetUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00713490
void GameModeExplore::RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage()
{
    Handler_0x00713490* h = new Handler_0x00713490();
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard
            = PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            (unsigned int*)&PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00713520_GameModeExplore_RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore,
    PerformSecondaryActionOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage>
    Handler_0x00713520;
template <> inline Handler_0x00713520::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformSecondaryActionOnTargetUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00713520
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage()
{
    Handler_0x00713520* h = new Handler_0x00713520();
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard
            = PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            (unsigned int*)&PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x007135B0_GameModeExplore_RegisterHandler_PerformDefaultActionOnTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformDefaultActionOnTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x007135B0;
template <> inline Handler_0x007135B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformDefaultActionOnTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage);
}

// FUNCTION: 0x007135B0
void GameModeExplore::RegisterHandler_PerformDefaultActionOnTargetMessage()
{
    Handler_0x007135B0* h = new Handler_0x007135B0();
    if ((PerformDefaultActionOnTargetMessage::GetType::s_guard & 1) == 0) {
        PerformDefaultActionOnTargetMessage::GetType::s_guard
            = PerformDefaultActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformDefaultActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PerformDefaultActionOnTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x00713640_GameModeExplore_RegisterHandler_PerformSecondaryActionOnTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformSecondaryActionOnTargetMessage,
    &GameModeExplore::HandleMessage>
    Handler_0x00713640;
template <> inline Handler_0x00713640::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformSecondaryActionOnTargetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage);
}

// FUNCTION: 0x00713640
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage()
{
    Handler_0x00713640* h = new Handler_0x00713640();
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0) {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard
            = PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&PerformSecondaryActionOnTargetMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GameModes/0x0070B9E0_GameModeExplore_ForwardMessageToParty.cpp
// FUNCTION: 0x0070B9E0
bool GameModeExplore::ForwardMessageToParty(void* message)
{
    if (g_clientExoApp->GetParty()) {
        CCParty* p = g_clientExoApp->GetParty();
        Messages::Send(message, p ? (void*)((char*)p + 0x18) : (void*)0);
    }
    return true;
}

// From src/GameModes/0x0070D550_GameModeExplore_ValidTarget.cpp
// FUNCTION: 0x0070D550
bool GameModeExplore::ValidTarget(void* t, int flags)
{
    ExploreTarget* target = (ExploreTarget*)t;
    if (target == 0)
        return false;
    int kind = target->kind;
    if (kind == 6) {
        if ((void*)target == g_clientExoApp->GetControlledCreature()) {
            if ((flags & 1) == 0)
                return false;
        } else {
            Creature* owner = target->GetOwner();
            if (owner->vf116() != 0) {
                if ((flags & 0x40) == 0)
                    return false;
            } else {
                Creature* c = target->GetOwner();
                if (c->stub.GetByte_0xC() == 0) {
                    if ((flags & 2) == 0)
                        return false;
                } else {
                    unsigned int id = target->attr.Get();
                    if (g_clientExoApp->GetParty()->IsInParty(id) == 1) {
                        if ((flags & 0x80) == 0)
                            return false;
                    } else {
                        c = target->GetOwner();
                        if (c->stub.GetByte_0xC() != 0 && (flags & 4) == 0)
                            return false;
                    }
                }
            }
        }
    } else if (kind == 10) {
        if ((flags & 8) == 0)
            return false;
    } else if (kind == 12) {
        if ((flags & 0x10) == 0)
            return false;
    }
    return true;
}

// From src/GameModes/0x0070D6E0_GameModeExplore_UpdateHighlightedObject.cpp
// FUNCTION: 0x0070D6E0
void GameModeExplore::UpdateHighlightedObject()
{
    GameObject* piVar1 = (GameObject*)g_clientExoApp->GetObjectById(highlightedObject);
    unsigned int cursor = cursorObject;
    GameObject* piVar2 = (GameObject*)g_clientExoApp->GetObjectById(cursor);
    if (piVar1 != piVar2) {
        if (piVar1 != 0) {
            piVar1->SetHighlighted(0);
            highlightedObject = 0xffffffff;
        }
        if (piVar2 != 0) {
            piVar2->SetHighlighted(1);
            unsigned int v = reinterpret_cast<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                SmartData::InternalStorage, SmartData::ObserverNotification>*>((int*)piVar2 + 1)
                                 ->Get();
            highlightedObject = v;
        }
    }
}
