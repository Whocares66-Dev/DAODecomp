#include "GameModePartyPicker.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CCWayPoint.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CameraRig.h"
#include "EclipseGame.h"
#include "EC/ITimer.h"
#include "InputModes.h"
#include "SoundManager.h"
#include "SmartData/TokenManager.h"
#include "Quaternion.h"
#include "CAppearance.h"
#include "LookAt.h"
#include "MovementController.h"
#include "TlkString.h"
#include "LocString.h"
#include "AnimBase.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "OnlineFeatures.h"
#include "MessageRegistry.h"
#include "ExitPartyPickerMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PanCameraLeftMessage.h"
#include "PanCameraRightMessage.h"
#include "SubmitPartyChangesMessage.h"
#include "UnselectPartyMemberMessage.h"
#include "ClearPartyPickerMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"

extern Vector3 g_partyPickerMouseOverTint;

// FUNCTION: 0x00765830
void GameModePartyPicker::StageEntry::RefreshTint()
{
    static float s_unavailableTintAmount = 0.85f;
    switch (state) {
    case 1:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    case 3:
        SetTint(g_partyPickerMouseOverTint, s_unavailableTintAmount);
        break;
    default:
        SetTint(g_partyPickerMouseOverTint, 0.0f);
        break;
    }
}

// FUNCTION: 0x007658E0
void __fastcall GameModePartyPicker::RedrawMouseOverTint(StageEntry* entry)
{
    switch (entry->state) {
    case 1:
        entry->SetTint(s_mouseOverTint, 0.0f);
        return;
    case 3:
    case 5:
        entry->SetTint(g_partyPickerMouseOverTint, 0.0f);
        return;
    default:
        entry->SetTint(s_mouseOverTint, 0.0f);
        return;
    }
}

inline Messages::Private::MessageHandler::MessageHandler() { }

typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ExitPartyPickerMessage,
    &GameModePartyPicker::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const ExitPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ExitPartyPickerMessage);
}

// From src/GameModes/0x00765960_GameModePartyPicker_HandleMessage_ExitPartyPickerMessage.cpp
// FUNCTION: 0x00765960
bool GameModePartyPicker::HandleMessage_ExitPartyPickerMessage(const ::ExitPartyPickerMessage& messageRef)
{
    g_clientExoApp->guiSystem->ShowScene(0x22);
    phaseTimer = 0.0f;
    return leaving = true;
}

// FUNCTION: 0x00765990
bool GameModePartyPicker::HandleMessage_PanCameraLeftMessage(void* msg)
{
    CameraRig* rig = cameraRig;
    Math::Vector4f axis;
    Math::Vector4f pos;
    Quaternion* __restrict q = &rig->orientation;
    typedef Math::Vector4f* (Quaternion::*XAxisWithResult)(Math::Vector4f*);
    Math::Vector4f* ax = (q->*reinterpret_cast<XAxisWithResult>(static_cast<void (Quaternion::*)(float*)>(&Quaternion::GetXAxis)))(&axis);
    pos.v = _mm_sub_ps(rig->finalPosition.v, ax->v);
    cameraRig->SetPosition(&pos, 1.0f, 3);
    return true;
}

// FUNCTION: 0x007659E0
bool GameModePartyPicker::HandleMessage_PanCameraRightMessage(void* msg)
{
    Math::Vector4f axis;
    Math::Vector4f pos;
    Math::Vector4f* out = &axis;
    CameraRig* rig = cameraRig;
    Quaternion* __restrict q = &rig->orientation;
    typedef Math::Vector4f* (Quaternion::*XAxisWithResult)(Math::Vector4f*);
    Math::Vector4f* ax = (q->*reinterpret_cast<XAxisWithResult>(static_cast<void (Quaternion::*)(float*)>(&Quaternion::GetXAxis)))(out);
    pos.v = _mm_add_ps(rig->finalPosition.v, ax->v);
    cameraRig->SetPosition(&pos, 1.0f, 3);
    return true;
}

// FUNCTION: 0x00766040
void GameModePartyPicker::SelectEntry(StageEntry* entry)
{
    if (chosenCount < 4) {
        entry->state = 1;
        CCParty* party = g_clientExoApp->GetParty();
        if (!party->IsInCamp()) {
            unsigned int creatureId = entry->creature;
            g_clientExoApp->GetCreatureById(creatureId)->UpdatePortrait();
        }
        entry->clone->Play(entry->addAnimation, 1.0f, -2.0f, true);
        EclipseGame* game = EclipseGame::Get();
        double now = game->timerB4->GetTotalSeconds();
        if (now - lastSoundTime > s_selectSoundCooldownSeconds) {
            lastSoundTime = now;
            entry->clone->PlaySoundSet(entry->addSound, 1.0f, false);
        }
        entry->PlaceEffect();
        int i = 0;
        const ECBase::ECDynArray<unsigned int>& selected = *selectedPartyMember.GetValueAddress();
        for (; i < 4; ++i) {
            if (selected[i] == 0xffffffffu)
                break;
        }
        unsigned int creature = entry->creature;
        (*selectedPartyMember.GetValueAddress())[i] = creature;
        selectedPartyMember.NotifyObservers();
        entry->slot = i;
        chosenCount++;
        entry->RefreshTint();
    }
}

// FUNCTION: 0x007661B0
void GameModePartyPicker::DeselectEntry(StageEntry* entry)
{
    if (chosenCount > 0 && entry != 0 && entry->state == 1) {
        entry->state = 2;
        entry->clone->Play(entry->removeAnimation, 1.0f, -2.0f, true);
        EclipseGame* game = EclipseGame::Get();
        double t = game->timerB4->GetTotalSeconds();
        if (t - lastSoundTime > s_selectSoundCooldownSeconds) {
            lastSoundTime = t;
            entry->clone->PlaySoundSet(entry->removeSound, 1.0f, false);
        }
        if (entry->slot >= 0 && entry->slot < 4) {
            *(unsigned int*)selectedPartyMember.GetValueAddress()->At(entry->slot) = 0xffffffff;
            selectedPartyMember.NotifyObservers();
        }
        entry->slot = -1;
        chosenCount = chosenCount - 1;
        entry->RefreshTint();
    }
}

// From src/GameModes/0x00766570_GameModePartyPicker_RegisterHandler_ExitPartyPickerMessage.cpp
// FUNCTION: 0x00766570
void GameModePartyPicker::RegisterHandler_ExitPartyPickerMessage()
{
    Handler* h = new Handler();
    if ((ExitPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ExitPartyPickerMessage::GetType::s_guard = ExitPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ExitPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00766600_GameModePartyPicker_RegisterHandler_PanCameraLeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraLeftMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00766600;
template <> inline Handler_0x00766600::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraLeftMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraLeftMessage);
}

// FUNCTION: 0x00766600
void GameModePartyPicker::RegisterHandler_PanCameraLeftMessage()
{
    Handler_0x00766600* h = new Handler_0x00766600();
    if ((PanCameraLeftMessage::GetType::s_guard & 1) == 0) {
        PanCameraLeftMessage::GetType::s_guard = PanCameraLeftMessage::GetType::s_guard | 1;
        PanCameraLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PanCameraLeftMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00766680_GameModePartyPicker_RegisterHandler_PanCameraRightMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraRightMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00766680;
template <> inline Handler_0x00766680::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraRightMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraRightMessage);
}

// FUNCTION: 0x00766680
void GameModePartyPicker::RegisterHandler_PanCameraRightMessage()
{
    Handler_0x00766680* h = new Handler_0x00766680();
    if ((PanCameraRightMessage::GetType::s_guard & 1) == 0) {
        PanCameraRightMessage::GetType::s_guard = PanCameraRightMessage::GetType::s_guard | 1;
        PanCameraRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&PanCameraRightMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x00767060
bool GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage(void* msg)
{
    if (!showing && !leaving) {
        ApplyPartyChanges();
        ExitPartyPickerMessage exitMessage;
        return HandleMessage_ExitPartyPickerMessage(exitMessage);
    }
    return true;
}

// FUNCTION: 0x00767230
bool GameModePartyPicker::HandleMessage_ClearPartyPickerMessage(void* msg)
{
    unsigned char i = 0;
    do {
        {
            UnselectPartyMemberMessage m;
            m.field4 = i;
            HandleMessage_UnselectPartyMemberMessage(m);
        }
        i = i + 1;
    } while (i < 4);
    return true;
}

// From src/GameModes/0x00767AD0_GameModePartyPicker_RegisterHandler_SubmitPartyChangesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SubmitPartyChangesMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767AD0;
template <> inline Handler_0x00767AD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const SubmitPartyChangesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage);
}

// FUNCTION: 0x00767AD0
void GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage()
{
    Handler_0x00767AD0* h = new Handler_0x00767AD0();
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0) {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SubmitPartyChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SubmitPartyChangesMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00767B60_GameModePartyPicker_RegisterHandler_UnselectPartyMemberMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, UnselectPartyMemberMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767B60;
template <> inline Handler_0x00767B60::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const UnselectPartyMemberMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage);
}

// FUNCTION: 0x00767B60
void GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage()
{
    Handler_0x00767B60* h = new Handler_0x00767B60();
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0) {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnselectPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&UnselectPartyMemberMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00767BF0_GameModePartyPicker_RegisterHandler_ClearPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ClearPartyPickerMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00767BF0;
template <> inline Handler_0x00767BF0::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const ClearPartyPickerMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_ClearPartyPickerMessage);
}

// FUNCTION: 0x00767BF0
void GameModePartyPicker::RegisterHandler_ClearPartyPickerMessage()
{
    Handler_0x00767BF0* h = new Handler_0x00767BF0();
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0) {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ClearPartyPickerMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00768C10_GameModePartyPicker_RegisterHandler_SelectPartyMemberUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SelectPartyMemberUnderCursorMessage,
    &GameModePartyPicker::HandleMessage>
    Handler_0x00768C10;
template <> inline Handler_0x00768C10::MemberFunctionMessageHandler()
{
    typedef bool (GameModePartyPicker::*Callback)(const SelectPartyMemberUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x00768C10
void GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler_0x00768C10* h = new Handler_0x00768C10();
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

// FUNCTION: 0x00769750
void GameModePartyPicker::RegisterMessageHandlers()
{
    GameModePartyPicker* self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_SubmitPartyChangesMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ExitPartyPickerMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraLeftMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_PanCameraRightMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_UnselectPartyMemberMessage();
    self = (GameModePartyPicker*)MessageRegistry::Get();
    self->RegisterHandler_ClearPartyPickerMessage();
}

// The token name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
static __forceinline void ClearPartyPickerToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void*)&name));
}

// FUNCTION: 0x0076A980
GameModePartyPicker::~GameModePartyPicker()
{
    ClearPartyPickerToken(L"PartyPicker");
}

// FUNCTION: 0x0076AAB0
bool GameModePartyPicker::IsFinished()
{
    return finished;
}

// From src/GameModes/0x0076AAF0_GameModePartyPicker_GetClassInfo.cpp
// FUNCTION: 0x0076AAF0
Messages::ClassInfo* GameModePartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// The input mode and sound category names are the caller's temporaries (no /GS buffer cookie, as the original):
// inline helpers taking them by const reference.
static __forceinline void DeactivatePartyPickerInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void ResumeSoundCategory(const ECBase::ECString& name)
{
    SoundManager::Get()->SetCategoryPaused(name, false);
}

// FUNCTION: 0x0076BEC0
void GameModePartyPicker::Leave(int arg)
{
    if (scratchWaypoint) {
        delete scratchWaypoint;
        scratchWaypoint = 0;
    }
    g_clientExoApp->guiSystem->CloseScene(0x22);
    unsigned int i = 0;
    while (i < entries.InlineSize()) {
        entries[i].clone->ResetVisualState();
        StageEntry* e = &entries[i];
        if (e->clone) {
            delete e->clone;
            e->clone = 0;
        }
        ++i;
    }
    entries.Clear(0);
    lockedPartyMembers.GetValueAddress()->Clear(0);
    lockedPartyMembers.NotifyObservers();
    cameraRig->ClearBehaviours();
    cameraRig->SetPosition((const Math::Vector4f*)&savedCameraPosX, 0.0f, 0);
    cameraRig->SetOrientation((Quaternion*)&savedCameraOrientationX, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    CCModule* mod = g_clientExoApp->GetModule();
    mod->overrideArea->RestorePreviousActive();
    v0e4.Clear(0);
    v0f4.Clear(0);
    v104.Clear(0);
    v114.Clear(0);
    ResumeSoundCategory(L"ambient");
    ResumeSoundCategory(L"vfxamb_combat");
    {
        DeactivatePartyPickerInputMode(0, L"GameModePartyPicker");
    }
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076C6B0
SmartData::SmartObject* GameModePartyPicker::Clone()
{
    return (SmartData::SmartObject*)(new GameModePartyPicker(*this));
}
