// The original translation unit of the object 0x00765360..0x0076D190 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GameModePartyPicker.h"
#include "MapWithDescriptor.h"
#include "AnimBase.h"
#include "CCCreature.h"
#include "VfxManager.h"

Vector3 g_partyPickerMouseOverTint;

#include "CCVisualEffect.h"
#include "SmartData/Attribute.h"

template <> void std::vector<unsigned int>::resize(size_type);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
#include "VisualEffectParams.h"
#include "SubmitPartyChangesMessage.h"
#include "ECBase/ECString.h"
#include "ExitPartyPickerMessage.h"
#include "UnselectPartyMemberMessage.h"
#include "ClearPartyPickerMessage.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "CCParty.h"
#include "GdaTables.h"
#include "CCWayPoint.h"
template <> ECBase::ECDynArray<CCWayPoint *>::ECDynArray(unsigned int);
template <> void ECBase::ECDynArray<CCWayPoint *>::Clear(bool);
#include "CCModule.h"
#include "CRules.h"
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
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "CCCreatureStats.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "LodManager.h"
#include "OnlineFeatures.h"
#include "MessageRegistry.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PanCameraLeftMessage.h"
#include "PanCameraRightMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "Input.h"
#include "World.h"
#include "Math/Vector3.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IGraphicsInternal.h"
#include "SharedCharacterStage.h"
#include "CCObject.h"
#include "PartyPickerEntryLess.h"
#include "GUI/GUIManager.h"
#include "GUI/GUIPaperdoll.h"
#include <stdlib.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include "CResRef.h"
#include "Math/Vector4f.h"
#include "ModuleResourceManager.h"
#include "ECBase/ECDynArrayOps.h"

namespace
{
// the effect arguments PlaceEffect builds on the stack (row left unset; FreeBuffer_0xC frees the tint)
class StagePlaceArgs : public VisualEffectParams
{
  public:
    StagePlaceArgs()
    {
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~StagePlaceArgs()
    {
        ReleaseTint();
    }
};

} // namespace

#include "Messages/DataStream.h"

template <class T> template <class Pred> void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

Messages::ClassInfo GameModePartyPicker::s_classInfo = {-1, 0};

Messages::ClassInfo PanCameraLeftMessage::s_classInfo = {-1, 0};

Messages::ClassInfo PanCameraRightMessage::s_classInfo = {-1, 0};

unsigned int PanCameraLeftMessage::GetType::s_guard;

unsigned int PanCameraRightMessage::GetType::s_guard;

extern LodManager g_lodManager;

typedef ECBase::ECDynArray<GameModePartyPicker::StageEntry> StageEntryArray;

template <> __forceinline std::vector<unsigned int>::~vector() throw()
{
    _Tidy();
}

template __declspec(noinline) GameModePartyPicker::StageEntry &StageEntryArray::operator[](unsigned int);

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<GameModePartyPicker::StageEntry> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

inline GameModePartyPicker::StageEntry &GetStageEntry(StageEntryArray &entries, unsigned int index)
{
    if (index < entries.InlineSize())
        return entries.CheckedAt(index);
    return StageEntryArray::s_default;
}

inline GameModePartyPicker::StageEntry *StageEntryOrDefault(StageEntryArray &entries, unsigned int index)
{
    if (entries.RawFirst() != 0 && index < entries.size())
        return &entries.ElementAt(index);
    return &StageEntryArray::s_default;
}

inline const unsigned int &ObjIdConstAt(const ECBase::ECDynArray<unsigned int> &a, unsigned int n)
{
    if (n < a.size())
        return static_cast<const std::vector<unsigned int> &>(a)[n];
    return a.s_default;
}

inline unsigned int &ObjIdAt(ECBase::ECDynArray<unsigned int> &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return a.s_default;
}

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x00403C70 SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetValueAddressForChange

// FUNCTION: 0x00765360
GameModePartyPicker::StageEntry::StageEntry()
{
    creature = 0;
    clone = 0;
    state = 0;
    isLeader = false;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = 1;
    vfx = 0;
    vfxHandle = -1;
}

// FUNCTION: 0x00765390
GameModePartyPicker::StageEntry::StageEntry(unsigned int creatureId, CCCreature *stageClone, int entryState,
                                            bool isHero, int key, int entryStature, int effectRow)
{
    creature = creatureId;
    clone = stageClone;
    state = entryState;
    isLeader = isHero;
    sortKey = key;
    removeAnimation = 1;
    addAnimation = 1;
    slot = -1;
    stature = entryStature;
    vfx = effectRow;
    vfxHandle = -1;
}

// FUNCTION: 0x007653E0
GameModePartyPicker::StageEntry::~StageEntry()
{
    if (vfxHandle != -1)
    {
        VfxManager::Get()->Remove(vfxHandle, true);
    }
}

// FUNCTION: 0x00765400
void GameModePartyPicker::StageEntry::EndEffect(char immediate)
{
    unsigned int handle = vfxHandle;
    if (handle != 0xffffffff)
    {
        if (state != 1 && state != 7)
        {
            VfxManager::Get()->Remove(handle, false);
            vfxHandle = -1;
            return;
        }
        VfxManager::Get()->StartHeldEffect(handle);
        if (immediate != 0)
        {
            CCVisualEffect *fx = VfxManager::Get()->Find(vfxHandle);
            if (fx != 0)
            {
                fx->AdvancePhase();
            }
        }
    }
}

// FUNCTION: 0x00765470
void GameModePartyPicker::StageEntry::SetTint(Vector3 color, float amount)
{
    AnimBase *animation = clone->GetAnimation();
    if (animation != 0)
    {
        animation->SetTintColor(&color, false);
        animation->SetColorAlpha(amount);
    }
}

// From src/Messaging/0x007654B0_SubmitPartyChangesMessage_GetType.cpp
// FUNCTION: 0x007654B0
void *SubmitPartyChangesMessage::GetType()
{
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0)
    {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007654F0_ExitPartyPickerMessage_GetType.cpp
// FUNCTION: 0x007654F0
void *ExitPartyPickerMessage::GetType()
{
    if ((ExitPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ExitPartyPickerMessage::GetType::s_guard = ExitPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00765530_ExitPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00765530
void ExitPartyPickerMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00765590_UnselectPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00765590
void *UnselectPartyMemberMessage::GetType()
{
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0)
    {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007655D0_UnselectPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007655D0
void UnselectPartyMemberMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00765630_UnselectPartyMemberMessage_Read.cpp
// FUNCTION: 0x00765630
void UnselectPartyMemberMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt8(&slot);
}

// From src/Messaging/0x00765650_ClearPartyPickerMessage_GetType.cpp
// FUNCTION: 0x00765650
void *ClearPartyPickerMessage::GetType()
{
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007657C0
inline bool PartyPickerEntryLess::operator()(GameModePartyPicker::StageEntry a, GameModePartyPicker::StageEntry b) const
{
    bool r = a.sortKey < b.sortKey;
    return r;
}

// FUNCTION: 0x00765830
void GameModePartyPicker::StageEntry::RefreshTint()
{
    static float s_unavailableTintAmount = 0.85f;
    switch (state)
    {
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

// FUNCTION: 0x00765880
void GameModePartyPicker::StageEntry::Update(float dt)
{
    clone->DispatchAnimationEvents(false);
    clone->UpdateLookAt(dt);
    clone->UpdateCoarseSelectionActor();
    clone->UpdateMovement(dt);
    if (clone->field_0xCF4 != 0)
    {
        clone->field_0xCF4 = 0;
        EndEffect(0);
    }
}

// FUNCTION: 0x007658E0
void __fastcall GameModePartyPicker::RedrawMouseOverTint(StageEntry *entry)
{
    switch (entry->state)
    {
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

inline Messages::Private::MessageHandler::MessageHandler()
{
}

// FUNCTION: 0x00765950
void GameModePartyPicker::StageEntry::Refresh()
{
    RefreshTint();
}

// From
// src/GameModes/0x00765960_GameModePartyPicker_HandleMessage_ExitPartyPickerMessage.cpp
// FUNCTION: 0x00765960
bool GameModePartyPicker::HandleMessage_ExitPartyPickerMessage(const ::ExitPartyPickerMessage &messageRef)
{
    g_clientExoApp->guiSystem->ShowScene(0x22);
    phaseTimer = 0.0f;
    return leaving = true;
}

// FUNCTION: 0x00765990
bool GameModePartyPicker::HandleMessage_PanCameraLeftMessage(void *msg)
{
    CameraRig *rig = cameraRig;
    __declspec(align(16)) Vector3 axis;
    Math::Vector4f pos;
    Quaternion *__restrict q = &rig->orientation;
    Vector3 *ax = q->GetXAxis(&axis);
    pos.v = _mm_sub_ps(_mm_load_ps(&rig->finalPosition.x), _mm_load_ps(&ax->x));
    cameraRig->SetPosition(&pos, 1.0f, 3);
    return true;
}

// FUNCTION: 0x007659E0
bool GameModePartyPicker::HandleMessage_PanCameraRightMessage(void *msg)
{
    __declspec(align(16)) Vector3 axis;
    Math::Vector4f pos;
    CameraRig *rig = cameraRig;
    Quaternion *__restrict q = &rig->orientation;
    Vector3 *ax = q->GetXAxis(&axis);
    pos.v = _mm_add_ps(_mm_load_ps(&rig->finalPosition.x), _mm_load_ps(&ax->x));
    cameraRig->SetPosition(&pos, 1.0f, 3);
    return true;
}

// From src/Messaging/0x00765A30_ExitPartyPickerMessage_Clone.cpp
// FUNCTION: 0x00765A30
void *ExitPartyPickerMessage::Clone()
{
    return new ExitPartyPickerMessage(*this);
}

// From src/Messaging/0x00765AA0_ExitPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00765AA0
void *ExitPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ExitPartyPickerMessage");
    return &s_name;
}

// From src/Messaging/0x00765B10_UnselectPartyMemberMessage_Clone.cpp
// FUNCTION: 0x00765B10
void *UnselectPartyMemberMessage::Clone()
{
    return new UnselectPartyMemberMessage(*this);
}

// From src/Messaging/0x00765B80_UnselectPartyMemberMessage_GetName.cpp
// FUNCTION: 0x00765B80
void *UnselectPartyMemberMessage::GetName()
{
    static ECBase::ECString s_name(L"UnselectPartyMemberMessage");
    return &s_name;
}

// FUNCTION: 0x00765BF0 ECBase::ECDynArray<GameModePartyPicker::StageEntry>::operator[]

// From src/GUI/0x00765F90_GameModePartyPicker_StageEntry_PlaceEffect.cpp
// FUNCTION: 0x00765F90
void GameModePartyPicker::StageEntry::PlaceEffect()
{
    if (vfxHandle == -1)
    {
        if (vfx != 0)
        {
            StagePlaceArgs a;
            a.f0 = vfx;
            a.owner = clone->CGameObject_data.Get();
            vfxHandle = VfxManager::Get()->Place(&a, -1, 1, 0, 0, 0);
        }
    }
}

// FUNCTION: 0x00766040
void GameModePartyPicker::SelectEntry(StageEntry *entry)
{
    if (chosenCount < 4)
    {
        entry->state = 1;
        CCParty *party = g_clientExoApp->GetParty();
        if (!party->IsInCamp())
        {
            unsigned int creatureId = entry->creature;
            g_clientExoApp->GetCreatureById(creatureId)->UpdatePortrait();
        }
        entry->clone->Play(entry->addAnimation, 1.0f, -2.0f, true);
        EclipseGame *game = EclipseGame::Get();
        double now = game->timerB4->GetTotalSeconds();
        if (now - lastSoundTime > s_selectSoundCooldownSeconds)
        {
            lastSoundTime = now;
            entry->clone->PlaySoundSet(entry->addSound, 1.0f, false);
        }
        entry->PlaceEffect();
        int i = 0;
        const ECBase::ECDynArray<unsigned int> &selected = *selectedPartyMember.GetValueAddress();
        for (; i < 4; ++i)
        {
            if (ObjIdConstAt(selected, i) == 0xffffffffu)
                break;
        }
        unsigned int creature = entry->creature;
        ObjIdAt(*selectedPartyMember.GetValueAddressForChange(), i) = creature;
        selectedPartyMember.NotifyObservers();
        entry->slot = i;
        chosenCount++;
        entry->RefreshTint();
    }
}

// FUNCTION: 0x007661B0
void GameModePartyPicker::DeselectEntry(StageEntry *entry)
{
    if (chosenCount > 0 && entry != 0 && entry->state == 1)
    {
        entry->state = 2;
        entry->clone->Play(entry->removeAnimation, 1.0f, -2.0f, true);
        EclipseGame *game = EclipseGame::Get();
        double t = game->timerB4->GetTotalSeconds();
        if (t - lastSoundTime > s_selectSoundCooldownSeconds)
        {
            lastSoundTime = t;
            entry->clone->PlaySoundSet(entry->removeSound, 1.0f, false);
        }
        if (entry->slot >= 0 && entry->slot < 4)
        {
            *(unsigned int *)selectedPartyMember.GetValueAddress()->At(entry->slot) = 0xffffffff;
            selectedPartyMember.NotifyObservers();
        }
        entry->slot = -1;
        chosenCount = chosenCount - 1;
        entry->RefreshTint();
    }
}

// From
// src/GameModes/0x00766570_GameModePartyPicker_RegisterHandler_ExitPartyPickerMessage.cpp

namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *source, GraphicsStructures::Object *previous,
                                  CCCreature *creature);

}

static __forceinline GraphicsStructures::Object *EquipmentFromAnimation(AnimBase *animation)
{
    return static_cast<GraphicsStructures::Object *>(animation->modelLods->currentModel);
}

// FUNCTION: 0x007662A0
CCCreature *GameModePartyPicker::CreateStageClone(CCCreature *sourceCreature)
{

    CCCreature *src = sourceCreature;
    CCCreature *creature = new CCCreature(-1, 0, 1);
    creature->ResetFade();
    CAppearance *initialAppearance = src->appearance;
    unsigned short appearanceType = initialAppearance->appearanceType;
    creature->movementController.SetAppearanceType(appearanceType, src->GetGender());
    creature->CreateAnimBase(src->appearance->GetModelKind(0));
    creature->SetUnavailableLevels(0xe);
    creature->SetModelLodLevel(0);
    __declspec(align(16)) CAppearance copy;
    CAppearance *appearance = src->appearance;
    copy.CopyFrom(appearance);
    if (copy.originalAppearanceType != 0)
    {
        copy.SizeFromAprBase(copy.originalAppearanceType);
    }
    copy.SetSlotBaseItem(5, 0xffff);
    copy.SetSlotVariation(5, 0xff);
    unsigned char playerCharacter = src->charType;
    creature->SetIsPlayerCharacter(playerCharacter);
    creature->LoadAppearance(reinterpret_cast<int>(&copy), 0, 0, 0);
    creature->SetIsPlayerCharacter(0);
    LocString *loc = src->nameAttribute.GetValueAddress();
    const ECBase::ECString &text = *loc->GetText();
    creature->nameAttribute.GetValueAddress()->SetText(text);
    creature->nameAttribute.NotifyObservers();
    creature->SetMaxHealth(1);
    creature->SetCurrentHealth(1, 1);
    creature->CreateCoarseSelectionActor();
    creature->GetLookAt()->Enable();
    creature->SetLookAtTarget(scratchWaypoint->CGameObject_data.Get(), 2);
    creature->ForScript_SetSoundSet(&src->soundSetName, 0);
    creature->AddToScene(stageScene);
    AnimBase *a = src->GetAnimation();
    AnimBase *b = creature->GetAnimation();
    if (a == 0 || b == 0)
    {
        ECBase::ECString tmp;
        tmp = *loc->GetText();
    }
    else
    {
        GraphicsStructures::Object *eq1 = EquipmentFromAnimation(a);
        GraphicsStructures::Object *eq2 = EquipmentFromAnimation(b);
        GUI::CopyEquipmentToPaperCreature(eq1, eq2, creature);
    }

    return creature;
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ExitPartyPickerMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_ExitPartyPickerMessage);
}

// FUNCTION: 0x00766570
void GameModePartyPicker::RegisterHandler_ExitPartyPickerMessage()
{
    Handler *h = new Handler();
    if ((ExitPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ExitPartyPickerMessage::GetType::s_guard = ExitPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ExitPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ExitPartyPickerMessage::s_classInfo, h);
}

// From
// src/GameModes/0x00766600_GameModePartyPicker_RegisterHandler_PanCameraLeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraLeftMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00766600;

template <> inline Handler_0x00766600::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_PanCameraLeftMessage);
}

// FUNCTION: 0x00766600
void GameModePartyPicker::RegisterHandler_PanCameraLeftMessage()
{
    Handler_0x00766600 *h = new Handler_0x00766600();
    if ((PanCameraLeftMessage::GetType::s_guard & 1) == 0)
    {
        PanCameraLeftMessage::GetType::s_guard = PanCameraLeftMessage::GetType::s_guard | 1;
        PanCameraLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &PanCameraLeftMessage::s_classInfo, h);
}

// From
// src/GameModes/0x00766680_GameModePartyPicker_RegisterHandler_PanCameraRightMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraRightMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00766680;

template <> inline Handler_0x00766680::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_PanCameraRightMessage);
}

// FUNCTION: 0x00766680
void GameModePartyPicker::RegisterHandler_PanCameraRightMessage()
{
    Handler_0x00766680 *h = new Handler_0x00766680();
    if ((PanCameraRightMessage::GetType::s_guard & 1) == 0)
    {
        PanCameraRightMessage::GetType::s_guard = PanCameraRightMessage::GetType::s_guard | 1;
        PanCameraRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &PanCameraRightMessage::s_classInfo, h);
}

// FUNCTION: 0x00766AB0
void GameModePartyPicker::SetOpeningPoses()
{
    for (unsigned int i = 0; i < entries.size(); ++i)
    {
        StageEntry *entry = &GetStageEntry(entries, i);
        entry->RefreshTint();
        int transition;
        void *treeName;
        if (entry->state == 1 || entry->state == 7)
        {
            const unsigned int animation = entry->addAnimation;
            transition = GdaTables::GetAnimTransitionTo(animation);
            if (entry->addAnimation == 100)
                treeName = entry->clone->GetAnimation()->GetClipRootTreeName(100);
            else
                treeName = entry->clone->GetAnimation()->GetClipRootTreeName(transition);
            entry->PlaceEffect();
            entry->EndEffect(1);
        }
        else
        {
            const unsigned int animation = entry->removeAnimation;
            transition = GdaTables::GetAnimTransitionTo(animation);
            treeName = entry->clone->GetAnimation()->GetClipRootTreeName(transition);
        }
        if (treeName)
        {
            entry->clone->GetAnimation()->SetBlendTreePriority(treeName, 0);
        }
        entry->clone->Play(transition == 0 ? 1 : transition, 1.0f, -1.0f, 1);
    }
}

// FUNCTION: 0x00766C10
void GameModePartyPicker::ApplyPartyChanges()
{
    CCModule *module = g_clientExoApp->GetModule();
    unsigned moduleId = module->CGameObject_data.Get();
    CScriptEvent *events[4] = {};
    StageEntryArray *stageEntries = &entries;
    unsigned count = stageEntries->InlineSize();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            StageEntry *entry = StageEntryOrDefault(*stageEntries, i);
            CCParty *party = g_clientExoApp->GetParty();
            if (EclipseGame::Get())
            {
                unsigned id = StageEntryOrDefault(*stageEntries, i)->creature;
                CCCreature *creature = g_clientExoApp->GetCreatureById(id);
                unsigned int creatureId;
                if (creature && creature->tagText.length() && party->IsInPartyPool(creature->CGameObject_data.Get()) &&
                    ((creatureId = creature->CGameObject_data.Get()), creatureId != party->GetHero()))
                {
                    ECBase::ECString text;
                    int approval = party->ForScript_GetFollowerApproval(creature->CGameObject_data.Get());
                    const wchar_t *name = creature->tagText.c_str();
                    ECBase::ECString::Format(&text, L"%s/%d", name, approval);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'FRAT', &text, 0);
                }
            }

            switch (entry->state)
            {
            case 1: {
                if (entry->slot >= 0 && entry->slot < 4)
                {
                    CScriptEvent *event = new CScriptEvent;
                    event->creator = moduleId;
                    unsigned id = entry->creature;
                    event->SetObject(0, id);
                    event->type = 0x42;
                    int slot = entry->slot;
                    events[slot] = event;

                    if (EclipseGame::Get())
                    {
                        unsigned selectedId = (*stageEntries)[i].creature;
                        CCCreature *creature = g_clientExoApp->GetCreatureById(selectedId);
                        if (creature && creature->CGameObject_data.Get() != party->GetHero())
                        {
                            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'GFLW',
                                                                                         &creature->tagText, 0);
                        }
                    }
                }
                break;
            }
            case 2: {
                unsigned id = entry->creature;
                CCCreature *creature = g_clientExoApp->GetCreatureById(id);
                CCParty *current = g_clientExoApp->GetParty();
                if (current && !current->IsInCamp() && creature)
                    creature->ReleasePortrait();
                id = entry->creature;
                current->SetFollowerState(id, 2);

                CScriptEvent *event = new CScriptEvent;
                event->creator = moduleId;
                id = entry->creature;
                event->SetObject(0, id);
                event->type = 0x43;
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, event);
                break;
            }
            }
        } while (++i < count);
    }

    for (unsigned slot = 0; slot < 4; ++slot)
    {
        if (events[slot])
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, events[slot]);
    }

    CScriptEvent *event = new CScriptEvent;
    event->creator = moduleId;
    event->type = 0x47;
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, event);
}

// FUNCTION: 0x00767060
bool GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage(void *msg)
{
    if (!showing && !leaving)
    {
        ApplyPartyChanges();
        ExitPartyPickerMessage exitMessage;
        return HandleMessage_ExitPartyPickerMessage(exitMessage);
    }
    return true;
}

// A field's value taken as a copy of its bytes. VC8 lowers the copy to a plain
// load only late, so the slot is compared register against register and the
// state's `== 1` is not yet a memory-immediate compare when constants are
// considered for registers (with `entry.state == 1` written directly the
// constant 1, shared with `return true`, reserves ebx and the message and the
// element offset swap ebx and ebp).
template <class T> static __forceinline T FieldValue(const T &field)
{
    T value;
    memcpy(&value, &field, sizeof(T));
    return value;
}

// FUNCTION: 0x00767100
bool GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage(const ::UnselectPartyMemberMessage &message)
{
    if (g_clientExoApp->GetParty()->partyPickerGuiStatus.Get() == 2)
    {
        for (unsigned int i = 0; i < entries.size(); ++i)
        {
            StageEntry &entry = GetStageEntry(entries, i);
            if (FieldValue(entry.slot) == message.slot && !FieldValue(entry.isLeader) && FieldValue(entry.state) == 1)
            {
                DeselectEntry(&entry);
                return true;
            }
        }
    }

    GUI::GUIManager::Get()->PlayGUISound(0x40, L"Click");
    return true;
}

// FUNCTION: 0x00767230
bool GameModePartyPicker::HandleMessage_ClearPartyPickerMessage(void *msg)
{
    unsigned char i = 0;
    do
    {
        {
            UnselectPartyMemberMessage m;
            m.slot = i;
            HandleMessage_UnselectPartyMemberMessage(m);
        }
        i = i + 1;
    } while (i < 4);
    return true;
}

extern CRules *g_rules;

extern ECBase::ECString g_partyPickerName;

extern Eclipse::IGraphicsInternal *g_graphics;

union PackedValue {
    __m128d doubles;
    __m128 floats;
};

static __forceinline __m128 DifferenceOfPackedPoints(__m128d end, __m128d origin)
{
    PackedValue a, b;
    a.doubles = origin;
    b.doubles = end;
    return _mm_sub_ps(b.floats, a.floats);
}

// The count with the start read once through a volatile reference (the element
// access reads it again), and the element by its start pointer when the index
// is in range, else the static default (no checked access).
static __forceinline unsigned int PickedCount(StageEntryArray &entries)
{
    GameModePartyPicker::StageEntry *first =
        static_cast<GameModePartyPicker::StageEntry *volatile &>(entries.RawFirstRef());
    return first ? (unsigned int)(entries.RawLast() - first) : 0;
}

static __forceinline GameModePartyPicker::StageEntry &PickedEntry(StageEntryArray &entries, unsigned int index)
{
    if (index < PickedCount(entries))
        return entries.RawFirst()[index];
    return StageEntryArray::s_default;
}

static __forceinline void SetVec(Math::Vector4f &v, float xx, float yy, float zz)
{
    v.x = xx;
    v.y = yy;
    v.z = zz;
}

// FUNCTION: 0x007672C0
void GameModePartyPicker::SetStageCamera()
{
    static float s_fieldOfView = 30.0f;
    static float s_distanceNarrow = 7.75f;
    static float s_distanceWide = 7.0f;
    static float s_sideOffset = -0.5f;
    static float s_heightOffset = 2.5f;

    cameraRig->ClearBehaviours();
    cameraRig->SetCollisionMode(0, true);
    cameraRig->SetFOV(s_fieldOfView, 0.0f, 0);

    Math::Vector4f forward, center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    SetVec(forward, 1.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < entries.InlineSize(); ++i)
    {
        if (GetStageEntry(entries, i).isLeader)
        {
            __m128 facing = GetStageEntry(entries, i).clone->orientation.v;
            _ReadBarrier();
            forward.v = facing;
            center.v = GetStageEntry(entries, i).clone->position.v;
            break;
        }
    }

    float distance = s_distanceNarrow;
    Graphics::ICamera *camera =
        static_cast<Graphics::ICamera *>(static_cast<Graphics::ISceneInstance *>(stageScene)->GetCamera());
    if (camera && camera->GetAspectRatio() >= 1.600000023841858)
        distance = s_distanceWide;

    Math::Vector4f side, height, lateral, pos;
    {
        float zero = 0.0f;
        SetVec(side, forward.y - forward.z * zero, forward.z * zero - forward.x, forward.x * zero - forward.y * zero);
        height.x = 0.0f;
        height.y = 0.0f;
        height.z = s_heightOffset;
        lateral.x = (volatile float &)side.x * s_sideOffset;
        lateral.y = s_sideOffset * side.y;
        lateral.z = s_sideOffset * side.z;
        side.x = distance * forward.x;
        side.y = distance * forward.y;
        side.z = distance * forward.z;
        pos.v = _mm_add_ps(_mm_add_ps(_mm_add_ps(side.v, center.v), lateral.v), height.v);
        cameraRig->SetPosition(&pos, 0.0f, 0);
    }

    height.x = 0.0f;
    PackedValue origin;
    origin.floats = cameraRig->finalPosition.v;
    height.y = 0.0f;
    height.z = 0.75f;
    Math::Vector4f direction;
    PackedValue target;
    target.floats = _mm_add_ps(height.v, center.v);
    direction.v = DifferenceOfPackedPoints(target.doubles, origin.doubles);
    direction.v = *(__m128 *)Vector3::Normalized((Vector3 *)&height, (Vector3 *)&direction);

    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(*(Vector3 *)&direction),
                                                Vector3::Elevation((Vector3 *)&direction), 0.0f);
    cameraRig->SetOrientation(&q, 0.0f, false);
}

// FUNCTION: 0x00769750
void GameModePartyPicker::RegisterMessageHandlers()
{
    GameModePartyPicker *self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_SubmitPartyChangesMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_ExitPartyPickerMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_PanCameraLeftMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_PanCameraRightMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_UnselectPartyMemberMessage();
    self = (GameModePartyPicker *)MessageRegistry::Get();
    self->RegisterHandler_ClearPartyPickerMessage();
}

// From
// src/GameModes/0x00768C10_GameModePartyPicker_RegisterHandler_SelectPartyMemberUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SelectPartyMemberUnderCursorMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00768C10;

template <> inline Handler_0x00768C10::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x00768C10
void GameModePartyPicker::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler_0x00768C10 *h = new Handler_0x00768C10();
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard =
            SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectPartyMemberUnderCursorMessage::s_classInfo, h);
}

// FUNCTION: 0x00768AE0
bool GameModePartyPicker::HandleMessage_SelectPartyMemberUnderCursorMessage(void *msg)
{
    if (showing || leaving)
        return true;
    if (g_clientExoApp->GetParty()->partyPickerGuiStatus.Get() != 2)
        return true;
    if (g_clientExoApp->guiSystem->MouseOverInterface())
        return true;
    StageEntry *entry = PickEntryUnderCursor();
    if (entry == 0 || entry->isLeader)
        return true;
    switch (entry->state)
    {
    case 1:
        DeselectEntry(entry);
        break;
    case 2:
        SelectEntry(entry);
        break;
    }
    RedrawMouseOverTint(entry);
    return true;
}

// FUNCTION: 0x007675B0
GameModePartyPicker::StageEntry *GameModePartyPicker::PickEntryUnderCursor()
{
    struct Scratch
    {
        __forceinline Scratch() : world(g_clientExoApp->world)
        {
        }
        int pad0[2];
        union {
            int axis;
            unsigned int hitId;
        };
        World *world;
        Math::Vector4f vA;
        int pad20[2];
        int out[2];
        Math::Vector4f vB;
        Math::Vector4f vD;
        Math::Vector4f dir;
        World::RaycastHit hits[32];
    } query;
    Math::Vector4f &vA = query.vA;
    Math::Vector4f &vB = query.vB;
    int *out = query.out;
    World::RaycastHit *hits = query.hits;
    query.axis = 0x2b;
    Input::Get()->AxisPair(out, &query.axis);
    Graphics::ICamera *q = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (out[0] <= -1)
        return 0;
    if (out[1] <= -1)
        return 0;
    if (q == 0)
        return 0;
    vA.x = 0.0f;
    vA.y = 0.0f;
    vA.z = 0.0f;

    vB.x = 0.0f;
    vB.y = 0.0f;
    vB.z = 0.0f;

    q->UnprojectScreenPoint(out[0], out[1], &vA, &vB);
    PackedValue origin, end;
    origin.floats = _mm_load_ps(&vA.x);
    end.floats = _mm_load_ps(&vB.x);
    query.vD.v = DifferenceOfPackedPoints(end.doubles, origin.doubles);
    Vector3::Normalized(&query.dir, &query.vD);
    void *scene = static_cast<Graphics::ISceneInstance *>(stageScene)->GetPhysicsScene(0);
    int n = query.world->Raycast(hits, 0x20, &vA, &query.dir, 2, true, static_cast<Physics::IPhysicsScene *>(scene));
    if (n <= 0)
        return 0;
    qsort(hits, n, sizeof(World::RaycastHit), &World::CompareHitsByCameraDistance);
    static unsigned int s_preferredHitId = -1;
    int preferredIndex = -1;
    int i = 0;
    unsigned int &hitId = query.hitId;
    hitId = 0xffffffff;
    while (i < n)
    {
        World::RaycastHit &hit = hits[i];
        if (hit.type != 2 || (hit.collisionFlags & 0x20000) == 0)
        {
            hitId = hit.objectId;
            break;
        }
        if (preferredIndex == -1 || hit.objectId == s_preferredHitId)
            preferredIndex = i;
        i = i + 1;
    }
    if (preferredIndex != -1)
    {
        if (hitId == 0xffffffff)
            hitId = hits[preferredIndex].objectId;
    }
    if (hitId == 0xffffffff)
        return 0;
    for (unsigned int i = 0; i < PickedCount(entries); ++i)
    {
        StageEntry &e = PickedEntry(entries, i);
        if (e.clone->CGameObject_data.Get() == hitId)
            return &PickedEntry(entries, i);
    }
    return 0;
}

// FUNCTION: 0x00767830
void GameModePartyPicker::ReadEntryRows()
{
    ECBase::ECString partyName = g_partyPickerName;
    if (g_clientExoApp->GetModule())
    {
        partyName = g_clientExoApp->GetModule()->GetPartyPicker();
    }
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTableByName(&partyName);
    if (!table)
    {
        return;
    }
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        StageEntry &entry = GetStageEntry(entries, i);
        ECBase::ECString rowName;
        ECBase::ECString creatureName(L"");
        int row = 0;
        unsigned creatureId = entry.creature;
        CClientExoApp *app = g_clientExoApp;
        CCCreature *creature = app->GetCreatureById(creatureId);
        if (creature != 0)
        {
            creatureName = creature->tagText;
        }
        int rowIndex = 0;
        int rowCount = table->vf14();
        if (rowCount > 0)
        {
            do
            {
                table->GetStringByRowIndex(rowIndex, 0x88578372, &rowName);
                if (rowName == creatureName)
                {
                    row = rowIndex;
                    break;
                }
                ++rowIndex;
            } while (rowIndex < table->vf14());
        }
        int value;
        table->GetIntByRowIndex(row, 0xa1a48550, &value);
        entry.addAnimation = value;
        table->GetIntByRowIndex(row, 0xfca8f41d, &value);
        entry.removeAnimation = value;
        table->GetIntByRowIndex(row, 0x50853e6b, &value);
        entry.addSound = value;
        table->GetIntByRowIndex(row, 0xfd7493a7, &value);
        entry.removeSound = value;
    }
}

// From
// src/GameModes/0x00767AD0_GameModePartyPicker_RegisterHandler_SubmitPartyChangesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SubmitPartyChangesMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00767AD0;

template <> inline Handler_0x00767AD0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage);
}

// FUNCTION: 0x00767AD0
void GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage()
{
    Handler_0x00767AD0 *h = new Handler_0x00767AD0();
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0)
    {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SubmitPartyChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SubmitPartyChangesMessage::s_classInfo, h);
}

// From
// src/GameModes/0x00767B60_GameModePartyPicker_RegisterHandler_UnselectPartyMemberMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, UnselectPartyMemberMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00767B60;

template <> inline Handler_0x00767B60::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage);
}

// FUNCTION: 0x00767B60
void GameModePartyPicker::RegisterHandler_UnselectPartyMemberMessage()
{
    Handler_0x00767B60 *h = new Handler_0x00767B60();
    if ((UnselectPartyMemberMessage::GetType::s_guard & 1) == 0)
    {
        UnselectPartyMemberMessage::GetType::s_guard = UnselectPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnselectPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &UnselectPartyMemberMessage::s_classInfo, h);
}

// From
// src/GameModes/0x00767BF0_GameModePartyPicker_RegisterHandler_ClearPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, ClearPartyPickerMessage,
                                                        &GameModePartyPicker::HandleMessage>
    Handler_0x00767BF0;

template <> inline Handler_0x00767BF0::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModePartyPicker::HandleMessage_ClearPartyPickerMessage);
}

// FUNCTION: 0x00767BF0
void GameModePartyPicker::RegisterHandler_ClearPartyPickerMessage()
{
    Handler_0x00767BF0 *h = new Handler_0x00767BF0();
    if ((ClearPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ClearPartyPickerMessage::GetType::s_guard = ClearPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ClearPartyPickerMessage::s_classInfo, h);
}

// FUNCTION: 0x00768B80 ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::IndexOf

// The token name is the caller's temporary, converted from the literal at the
// call (no /GS buffer cookie, as the original): an inline helper taking const
// ECString&.
static __forceinline void ClearPartyPickerToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

// FUNCTION: 0x0076A100 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0076A180 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>::GetMemberName

// FUNCTION: 0x0076A200 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0076A220 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0076A250 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x0076A270
template <>
inline void *SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> > >::GetValue()
{
    return (void *)&(*container)[index];
}

// FUNCTION: 0x0076A2A0 ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=

// FUNCTION: 0x0076A870 ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x0076A8D0 ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=

// FUNCTION: 0x0076A980
GameModePartyPicker::~GameModePartyPicker()
{
    ClearPartyPickerToken(L"PartyPicker");
}

// FUNCTION: 0x0076AAB0
inline bool GameModePartyPicker::IsFinished()
{
    return finished;
}

// From src/GameModes/0x0076AAF0_GameModePartyPicker_GetClassInfo.cpp
// FUNCTION: 0x0076AAF0
inline Messages::ClassInfo *GameModePartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076AB20
inline void GameModePartyPicker::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModePartyPicker::RegisterMessageHandlers();
    }
}

// This copy constructor assigns the vector base after default construction.
template <>

// FUNCTION: 0x0076AB70
ECBase::ECDynArray<GameModePartyPicker::StageEntry>::ECDynArray(
    const ECBase::ECDynArray<GameModePartyPicker::StageEntry> &other)
{
    std::vector<GameModePartyPicker::StageEntry>::operator=(other);
}

// FUNCTION: 0x0076ABD0 ECBase::ECDynArray::Sort
template __declspec(noinline) void ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Sort<PartyPickerEntryLess>(
    const PartyPickerEntryLess &);

// FUNCTION: 0x0076AE60
ECBase::ECDynArray<CCWayPoint *> SharedCharacterStage::GetObjectList()
{
    return objects;
}

static __forceinline void CopyStageVector(Math::Vector4f &destination, const Math::Vector4f *source)
{
    destination.v = source->v;
}

// FUNCTION: 0x0076AE90
void GameModePartyPicker::SortAndPlaceEntries()
{
    unsigned nextShort, nextTall, nextMedium;
    nextShort = 0;
    nextMedium = 0;
    nextTall = 0;
    unsigned i;
    entries.Sort(PartyPickerEntryLess());

    for (i = 0; i < entries.size(); ++i)
    {
        Math::Vector4f orientation;
        Math::Vector4f position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        orientation.x = 0.0f;
        orientation.y = 0.0f;
        orientation.z = 0.0f;
        ECBase::ECString name(L"");
        if (g_clientExoApp)
        {
            unsigned id = entries.GetOrDefault(i)->creature;
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            if (creature)
                name = creature->tagText;
        }

        bool foundNamedMark = false;
        for (unsigned j = 0; j < v114.size(); ++j)
        {
            CCWayPoint *mark = *v114.GetOrDefault(j);
            ECBase::ECString markName(mark->tagText);
            // GatherStageMarks collects names prefixed with "char_".
            markName = markName.Right(markName.GetLength() - 5);
            if (markName.EqualsNoCase(name))
            {
                CopyStageVector(position, &(*v114.GetOrDefault(j))->position);
                CopyStageVector(orientation, &(*v114.GetOrDefault(j))->orientation);
                foundNamedMark = true;
                break;
            }
        }

        if (!foundNamedMark)
        {
            switch (entries.GetOrDefault(i)->stature)
            {
            case 0: {
                unsigned index = nextShort;
                if (index < v0e4.size())
                {
                    CopyStageVector(position, &(*v0e4.GetOrDefault(index))->position);
                    CopyStageVector(orientation, &(*v0e4.GetOrDefault(index))->orientation);
                    nextShort = index + 1;
                }
                break;
            }
            case 2: {
                unsigned index = nextTall;
                if (index < v104.size())
                {
                    CopyStageVector(position, &(*v104.GetOrDefault(index))->position);
                    CopyStageVector(orientation, &(*v104.GetOrDefault(index))->orientation);
                    nextTall = index + 1;
                }
                break;
            }
            default: {
                unsigned index = nextMedium;
                if (index < v0f4.size())
                {
                    CopyStageVector(position, &(*v0f4.GetOrDefault(index))->position);
                    CopyStageVector(orientation, &(*v0f4.GetOrDefault(index))->orientation);
                    nextMedium = index + 1;
                }
                break;
            }
            }
        }

        CCCreature *positionClone = entries.GetOrDefault(i)->clone;
        positionClone->SetPosition(&position, false);
        CCCreature *orientationClone = entries.GetOrDefault(i)->clone;
        orientationClone->SetOrientation(&orientation.v);
    }
}

// FUNCTION: 0x0076B450 ECBase::ECDynArray<GameModePartyPicker::StageEntry>::Clear

// FUNCTION: 0x0076B540 ECBase::ECDynArray<?>::FindOrAppend

// FUNCTION: 0x0076B590 ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x0076B610 ECBase::ECDynArray<SmartData::Attribute<unsigned int>>::Clear

// FUNCTION: 0x0076B6F0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0076B770 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0076B7F0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x0076B830 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x0076B8A0
GameModePartyPicker::GameModePartyPicker(const GameModePartyPicker &other)
    : GameMode(other), stageScene(other.stageScene), entries(other.entries), finished(other.finished),
      hoveredEntry(other.hoveredEntry), showing(other.showing), leaving(other.leaving), chosenCount(other.chosenCount),
      savedCameraPosX(other.savedCameraPosX), savedCameraPosY(other.savedCameraPosY),
      savedCameraPosZ(other.savedCameraPosZ), savedCameraOrientationX(other.savedCameraOrientationX),
      savedCameraOrientationY(other.savedCameraOrientationY), savedCameraOrientationZ(other.savedCameraOrientationZ),
      savedCameraOrientationW(other.savedCameraOrientationW), savedCameraFov(other.savedCameraFov),
      phaseTimer(other.phaseTimer), lastSoundTime(other.lastSoundTime), scratchWaypoint(other.scratchWaypoint),
      v0e4(other.v0e4), v0f4(other.v0f4), v104(other.v104), v114(other.v114),
      selectedPartyMember(other.selectedPartyMember), mouseOverName(other.mouseOverName),
      mouseOverDescription(other.mouseOverDescription), lockedPartyMembers(other.lockedPartyMembers)
{
}

// FUNCTION: 0x0076BAB0
GameModePartyPicker::GameModePartyPicker(int a, void *b)
    : GameMode(a, b), entries(), savedCameraPosX(0.0f), savedCameraPosY(0.0f), savedCameraPosZ(0.0f),
      savedCameraOrientationX(0.0f), savedCameraOrientationY(0.0f), savedCameraOrientationZ(0.0f),
      savedCameraOrientationW(1.0f), lastSoundTime(0.0), v0e4(), v0f4(), v104(), v114(),
      selectedPartyMember(ECBase::ECDynArray<unsigned int>(0)), mouseOverName(ECBase::ECString()),
      mouseOverDescription(ECBase::ECString()),
      lockedPartyMembers(ECBase::ECDynArray<SmartData::Attribute<unsigned int> >(0))
{
    modeNumber = 12;
    stageScene = 0;
    SmartData::TokenManager::Get()->RegisterToken(L"PartyPicker", this);
    selectedPartyMember.GetValueAddress()->resize(4);
    selectedPartyMember.NotifyObservers();
    mouseOverName.GetValueAddress()->Assign(L"");
    mouseOverName.NotifyObservers();
    mouseOverDescription.GetValueAddress()->Assign(L"");
    mouseOverDescription.NotifyObservers();
    AddNamedMember(L"SelectedPartyMember", &selectedPartyMember);
    AddNamedMember(L"MouseOverName", &mouseOverName);
    AddNamedMember(L"MouseOverDescription", &mouseOverDescription);
    AddNamedMember(L"LockedPartyMembers", &lockedPartyMembers);
}

// The input mode and sound category names are the caller's temporaries (no /GS
// buffer cookie, as the original): inline helpers taking them by const
// reference.
static __forceinline void DeactivatePartyPickerInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void ResumeSoundCategory(const ECBase::ECString &name)
{
    SoundManager::Get()->SetCategoryPaused(name, false);
}

// FUNCTION: 0x0076BEC0
void GameModePartyPicker::Leave(int arg)
{
    if (scratchWaypoint)
    {
        delete scratchWaypoint;
        scratchWaypoint = 0;
    }
    g_clientExoApp->guiSystem->CloseScene(0x22);
    unsigned int i = 0;
    while (i < entries.InlineSize())
    {
        GetStageEntry(entries, i).clone->ResetVisualState();
        StageEntry *e = &GetStageEntry(entries, i);
        if (e->clone)
        {
            delete e->clone;
            e->clone = 0;
        }
        ++i;
    }
    entries.Clear(0);
    lockedPartyMembers.GetValueAddress()->Clear(0);
    lockedPartyMembers.NotifyObservers();
    cameraRig->ClearBehaviours();
    cameraRig->SetPosition((const Math::Vector4f *)&savedCameraPosX, 0.0f, 0);
    cameraRig->SetOrientation((Quaternion *)&savedCameraOrientationX, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    CCModule *mod = g_clientExoApp->GetModule();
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

template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    unsigned int const &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

static __forceinline void AddUniqueLockedMember(ECBase::ECDynArray<SmartData::Attribute<unsigned> > &list,
                                                const SmartData::Attribute<unsigned> &value)
{
    if (list.IndexOf(value) == -1)
        list.push_back(value);
}

static __forceinline void LockPartyMember(
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned> >, SmartData::IndexedMemberLookup> &members,
    unsigned id)
{
    AddUniqueLockedMember(*members.GetValueAddress(), SmartData::Attribute<unsigned>(id));
}

static __forceinline void SetSelectedPartyMember(
    SmartData::Attribute<ECBase::ECDynArray<unsigned>, ObjectIDArrayMemberLookup> &members, int slot, unsigned id)
{
    (*members.GetValueAddress())[slot] = id;
}

// FUNCTION: 0x0076C170
void GameModePartyPicker::BuildEntries()
{
    extern CRules *g_rules;
    extern ECBase::ECString g_partyPickerName;

    CCParty *party = g_clientExoApp->GetParty();
    ECBase::ECString tableName = g_partyPickerName;
    if (g_clientExoApp->GetModule())
        tableName = g_clientExoApp->GetModule()->GetPartyPicker();
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTableByName(&tableName);
    if (!table)
        return;

    int i = 0;
    if (i < party->GetPartyPoolCount())
    {
        ECBase::ECDynArray<unsigned> &pool = *party->poolMembers.GetValueAddress();
        do
        {
            unsigned id = pool[i];
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            if (!creature->isSummonedCreature.Get())
            {
                creature->stats.Get()->RefreshCreatureAttributes();
                int state = party->ForScript_GetFollowerState(id);
                bool leader = party->leader.Get() == id;
                int key = 0x7fffffff, stature = 1;
                ECBase::ECString animation(L"");
                int vfx = 0;
                for (int row = 0; row < table->vf14(); ++row)
                {
                    ECBase::ECString tag;
                    table->GetStringByRowIndex(row, 0x88578372, &tag);
                    if (tag == creature->tagText)
                    {
                        table->GetIntByRowIndex(row, 0x66fbc936, &key);
                        table->GetIntByRowIndex(row, 0xf495ce71, &stature);
                        table->GetStringByRowIndex(row, 0x70f463fa, &animation);
                        table->GetIntByRowIndex(row, 0x9512145e, &vfx);
                        break;
                    }
                }
                CCCreature *clone = CreateStageClone(creature);
                clone->ApplyAnimationTree(1, &animation, false);
                entries.push_back(StageEntry(id, clone, state, leader, key, stature, vfx));
            }
        } while (++i < party->GetPartyPoolCount());
    }
    for (unsigned index = 0; index < entries.size(); ++index)
    {
        StageEntry &entry = GetStageEntry(entries, index);
        if (entry.state == 7 || entry.isLeader)
        {
            LockPartyMember(lockedPartyMembers, entry.creature);
            lockedPartyMembers.NotifyObservers();
        }
        if (entry.state == 1 || entry.state == 7 || entry.isLeader)
        {
            if (chosenCount < 4)
            {
                entry.slot = chosenCount;
                SetSelectedPartyMember(selectedPartyMember, chosenCount, entry.creature);
                selectedPartyMember.NotifyObservers();
            }
            ++chosenCount;
        }
    }
}

// FUNCTION: 0x0076C620 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x0076C6B0
SmartData::SmartObject *GameModePartyPicker::Clone()
{
    return (SmartData::SmartObject *)(new GameModePartyPicker(*this));
}

// FUNCTION: 0x0076C720
void GameModePartyPicker::Update(float dt)
{
    static const float s_idleSeconds = 2.0f;
    GUI::GUIFadeToBlackLoading *fade =
        static_cast<GUI::GUIFadeToBlackLoading *>(g_clientExoApp->guiSystem->Scene(0x22));
    if (showing)
    {
        phaseTimer += dt;
        if (!fade || (fade->behaviourMask & 1) || fade->fadeComplete || !(phaseTimer < s_idleSeconds))
        {
            CCModule *module = g_clientExoApp->GetModule();
            unsigned id = module->CGameObject_data.Get();
            CScriptEvent *event = new CScriptEvent;
            event->creator = id;
            event->type = 0x68;
            g_clientExoApp->aiMaster->DeliverNow(id, id, 10, event);
            BuildEntries();
            SortAndPlaceEntries();
            ReadEntryRows();
            g_clientExoApp->GetModule()->overrideArea->ActivateSavingPrevious();
            SetOpeningPoses();
            SetStageCamera();
            g_clientExoApp->guiSystem->ShowScene(0x1b);
            g_clientExoApp->guiSystem->CloseScene(0x22);
            UpdateCursorShape(dt);
            showing = false;
        }
    }
    else if (leaving)
    {
        phaseTimer += dt;
        if (!fade || (fade->behaviourMask & 1) || fade->fadeComplete || !(phaseTimer < s_idleSeconds))
        {
            g_clientExoApp->guiSystem->CloseScene(0x1b);
            leaving = false;
            finished = true;
        }
    }
    else
    {
        StageEntry *entry = PickEntryUnderCursor();
        if (entry != hoveredEntry)
        {
            if (hoveredEntry)
            {
                hoveredEntry->RefreshTint();
                mouseOverName.GetValueAddress()->Assign(L"");
                mouseOverName.NotifyObservers();
                mouseOverDescription.GetValueAddress()->Assign(L"");
                mouseOverDescription.NotifyObservers();
            }
            hoveredEntry = entry;
            if (entry)
            {
                RedrawMouseOverTint(entry);
                StageEntry *hovered = hoveredEntry;
                unsigned creatureId = hovered->creature;
                CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
                if (creature)
                {
                    *mouseOverName.GetValueAddress() = *static_cast<ECBase::ECString *>(creature->GetNameText());
                    mouseOverName.NotifyObservers();
                    ECBase::ECString label = *LocString(0x4f7b7U).GetText();
                    CCCreatureStats *stats = creature->stats.Get();
                    *mouseOverDescription.GetValueAddress() =
                        label + L" " + ECBase::ECString(static_cast<long>(creature->GetLevel()), 0) + L" " +
                        stats->GetClassName();
                    mouseOverDescription.NotifyObservers();
                }
            }
        }
        for (unsigned i = 0; i < entries.InlineSize(); ++i)
            GetStageEntry(entries, i).Update(dt);
        UpdateCamera(dt);
        scratchWaypoint->SetPosition(&cameraRig->finalPosition, false);
        g_lodManager.Update(dt);
        VfxManager::Get()->Update(dt, false);
        UpdateInputContext();
        CCModule *module = g_clientExoApp->GetModule();
        module->overrideArea->Update(dt);
    }
}

// Orders the stage marks by tag.
struct Pred
{
    bool operator()(CCWayPoint *a, CCWayPoint *b) const
    {
        return static_cast<const CCWayPoint *>(a)->tagText < static_cast<const CCWayPoint *>(b)->tagText;
    }
};

static __forceinline void SortStageMarks(ECBase::ECDynArray<CCWayPoint *> &marks, Pred pred)
{
    CCWayPoint **first;
    CCWayPoint **last = std::_Checked_base(marks.end());
    first = std::_Checked_base(marks.begin());
    std::_Sort(first, last, last - first, pred);
}

static __forceinline SharedCharacterStage *StageArea()
{
    return static_cast<SharedCharacterStage *>(g_clientExoApp->GetModule()->overrideArea);
}

// FUNCTION: 0x0076CC90
void GameModePartyPicker::GatherStageMarks()
{
    for (unsigned int i = 0; i < StageArea()->GetObjectList().size(); ++i)
    {
        CCWayPoint *mark;
        CCWayPoint *found;
        mark = found = *StageArea()->GetObjectList().GetOrDefault(i);
        if (found != 0)
        {
            const ECBase::ECString *source = &found->tagText;
            ECBase::ECString tag = *source;
            if (tag.EqualsNoCase(L"char_tall", 9))
            {
                if (v104.IndexOf(mark) == -1)
                    v104.push_back(mark);
            }
            else if (tag.EqualsNoCase(L"char_med", 8))
            {
                if (v0f4.IndexOf(mark) == -1)
                    v0f4.push_back(mark);
            }
            else if (tag.EqualsNoCase(L"char_short", 10))
            {
                v0e4.FindOrAppend(mark);
            }
            else if (tag.EqualsNoCase(L"char_", 5))
            {
                v114.FindOrAppend(mark);
            }
        }
    }
    SortStageMarks(v0e4, Pred());
    SortStageMarks(v0f4, Pred());
    SortStageMarks(v104, Pred());
}

static __forceinline void ActivatePartyPickerInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

// FUNCTION: 0x0076CF40
void GameModePartyPicker::Enter()
{
    GameMode::Enter();
    ActivatePartyPickerInputMode(L"GameModePartyPicker");
    SoundManager::Get()->SetCategoryPaused(L"ambient", true);
    SoundManager::Get()->SetCategoryPaused(L"vfxamb_combat", true);
    finished = false;
    hoveredEntry = 0;
    scratchWaypoint = new CCWayPoint(0xffffffffu);
    chosenCount = 0;

    unsigned i = 0;
    const ECBase::ECDynArray<unsigned> &selected = *selectedPartyMember.GetValueAddress();
    for (; i < selected.InlineSize(); ++i)
    {
        (*selectedPartyMember.GetValueAddressForChange())[i] = 0xffffffffu;
        selectedPartyMember.NotifyObservers();
    }

    stageScene = g_clientExoApp->GetModule()->overrideArea->scene;
    GatherStageMarks();
    _mm_store_ps(&savedCameraPosX, cameraRig->finalPosition.v);
    *reinterpret_cast<Quaternion *>(&savedCameraOrientationX) = cameraRig->GetOrientation();
    savedCameraFov = cameraRig->GetFOV();
    g_clientExoApp->GetGUISystem()->ShowScene(0x22);
    phaseTimer = 0.0f;
    showing = true;
    leaving = false;
}

float GameModePartyPicker::s_selectSoundCooldownSeconds = 0.1f;

// The friendly glow colour (120, 100, 50) / 255: the exe keeps it as static data (0x00C02218) and copies it into the
// tint at start-up.
Vector3 DAT_00c02218(120.0f / 255.0f, 100.0f / 255.0f, 50.0f / 255.0f);

Vector3 GameModePartyPicker::s_mouseOverTint(DAT_00c02218);

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModePartyPicker::RunsWorld()
{
    return false;
}

// FUNCTION: 0x00AD2920 `dynamic initializer for 'DAT_00c374bc''
// FUNCTION: 0x00AD7D00 `dynamic atexit destructor for 'DAT_00c374bc''
MapWithDescriptor DAT_00c374bc((LocString()));
// FUNCTION: 0x00AD2950 `dynamic initializer for 'DAT_00c374f4''
// FUNCTION: 0x00AD7D10 `dynamic atexit destructor for 'DAT_00c374f4''
MapWithDescriptor DAT_00c374f4((LocString()));
// FUNCTION: 0x00AD2980 `dynamic initializer for 'DAT_00c3752c''
// FUNCTION: 0x00AD7D20 `dynamic atexit destructor for 'DAT_00c3752c''
MapWithDescriptor DAT_00c3752c((LocString()));
// FUNCTION: 0x00AD29B0 `dynamic initializer for 'DAT_00c37564''
// FUNCTION: 0x00AD7D30 `dynamic atexit destructor for 'DAT_00c37564''
MapWithDescriptor DAT_00c37564((LocString()));

template <>
inline bool SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> > >::IsValid()
{
    return index >= 0 && index < (int)container->size();
}
