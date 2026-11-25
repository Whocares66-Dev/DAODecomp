#pragma once
#include "NoWinClassMacros.h"
// GameModeExplore: a GameMode (sizeof 0x700). Drafted by tools/gen_headers.py from the matched files.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "AIMaster.h"
#include "GameMode.h"
#include <string>
#include <stddef.h>
#ifdef GetClassInfo
#undef GetClassInfo  // windows.h macros: they would rename the GetClassInfo/RegisterClass overrides (to ...A) and add two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
class AimRecord; class AttackTargetInfo; class FocusCameraOnObjectMessage; class GameObject; class PerformAbilityMessage; class UseObjectMessage; class Vector4f;
namespace ECBase { class ECString; }
namespace Messages { class ClassInfo; }
class ActivateAnalogTargetModeMessage;
class ActivateLinearTargetModeMessage;
class CameraZoomInMessage;
class CameraZoomOutMessage;
class CancelAbilityTargetingMessage;
class CenterOnMainPartyMemberMessage;
class CenterOnObjectMessage;
class CenterOnObjectUnderCursorMessage;
class DisableObjectGlowMessage;
class EnableObjectGlowMessage;
class FocusCameraOnObject;
class HideAllFloatiesMessage;
class MoveCharacterToLocationMessage;
class PerformAbilityMessage;
class PerformAbilityOnPlayerMessage;
class PerformAbilityOnSelectedTargetMessage;
class PerformAbilityOnTargetUnderCursorMessage;
class PerformDefaultActionOnTargetMessage;
class PerformPrimaryActionOnTargetUnderCursorMessage;
class PerformSecondaryActionOnTargetMessage;
class PerformSecondaryActionOnTargetUnderCursorMessage;
class PerformUseObjectMessage;
class PreMoveCharacterToLocationMessage;
class SelectHostileUnderCursorMessage;
class SelectNextCharacterMessage;
class SelectNextCreatureTargetMessage;
class SelectNextHostileTargetMessage;
class SelectNextUsableObjectMessage;
class SelectPartyMemberIndexMessage;
class SelectPartyMemberUnderCursorMessage;
class SelectPreviousCharacterMessage;
class SelectPreviousCreatureTargetMessage;
class SelectPreviousHostileTargetMessage;
class SelectPreviousUsableObjectMessage;
class SetQuickslotMessage;
class ShowAllFloatiesMessage;
class ShowPartyPickerMessage;
class TeleportPlayerMessage;
class ToggleFullPartySelectMessage;
class ToggleHoldPartyMessage;
class ToggleRunWalkMessage;
class ToggleTacticalCameraMessage;
namespace world { class Hit; }

class GameModeExplore : public GameMode {
public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
#ifdef DAOH_GCI_GUARD_T
    struct GetClassInfo { static DAOH_GCI_GUARD_T s_guard; };   // function-local-static guard idiom
#endif
    // Statics whose types the source files supply (DAOH_STATIC_<name>), until the data is typed.
#ifdef DAOH_STATIC_g_abilityTargetShape
    static DAOH_STATIC_g_abilityTargetShape g_abilityTargetShape;
#endif
#ifdef DAOH_STATIC_g_abilityTargeting
    static DAOH_STATIC_g_abilityTargeting g_abilityTargeting;
#endif
#ifdef DAOH_STATIC_g_aimLength
    static DAOH_STATIC_g_aimLength g_aimLength;
#endif
#ifdef DAOH_STATIC_g_aimSize
    static DAOH_STATIC_g_aimSize g_aimSize;
#endif
#ifdef DAOH_STATIC_s_cameraOrientationY
    static DAOH_STATIC_s_cameraOrientationY s_cameraOrientationY;
#endif
#ifdef DAOH_STATIC_s_cameraPivotPositionX
    static DAOH_STATIC_s_cameraPivotPositionX s_cameraPivotPositionX;
#endif
#ifdef DAOH_STATIC_s_cameraPivotPositionY
    static DAOH_STATIC_s_cameraPivotPositionY s_cameraPivotPositionY;
#endif
#ifdef DAOH_STATIC_s_cameraPositionX
    static DAOH_STATIC_s_cameraPositionX s_cameraPositionX;
#endif
#ifdef DAOH_STATIC_s_cameraPositionY
    static DAOH_STATIC_s_cameraPositionY s_cameraPositionY;
#endif
#ifdef DAOH_STATIC_s_dragBoxMoved
    static DAOH_STATIC_s_dragBoxMoved s_dragBoxMoved;
#endif
#ifdef DAOH_STATIC_s_dragSelecting
    static DAOH_STATIC_s_dragSelecting s_dragSelecting;
#endif
#ifdef DAOH_STATIC_s_guiTargetedPlayer
    static DAOH_STATIC_s_guiTargetedPlayer s_guiTargetedPlayer;
#endif
#ifdef DAOH_STATIC_s_movePressed
    static DAOH_STATIC_s_movePressed s_movePressed;
#endif
#ifdef DAOH_STATIC_s_pendingTargetId
    static DAOH_STATIC_s_pendingTargetId s_pendingTargetId;
#endif
#ifdef DAOH_STATIC_s_postCutsceneInputFilterTimer
    static DAOH_STATIC_s_postCutsceneInputFilterTimer s_postCutsceneInputFilterTimer;
#endif
#ifdef DAOH_STATIC_s_steeringReset
    static DAOH_STATIC_s_steeringReset s_steeringReset;
#endif
#ifdef DAOH_STATIC_s_targetRadius
    static DAOH_STATIC_s_targetRadius s_targetRadius;
#endif
    virtual void UpdateLookAtOffset();  // new slot 30, 0x0070B7D0
    virtual void vf7C();  // new slot 31, 0x00917480
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x0070B4B0
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0070E7B0
    virtual int RegisterClass();  // override slot 2, 0x007138D0
    virtual void RegisterMessageHandlers();  // override slot 3, 0x007136D0
    virtual ~GameModeExplore();  // override slot 4, 0x0070C750
    virtual void Enter();  // override slot 6, 0x0070E820
    virtual void Leave(int arg);  // override slot 7, 0x00711480
    virtual void Update(float dt);  // override slot 8, 0x00712F90
    virtual bool IsBaseMode();  // override slot 10, 0x004137C0
    virtual void OnPausedChanged(bool paused);  // override slot 15, 0x0070B950
    virtual int ShouldShowSelectionRings();  // override slot 16, 0x0070B540
    virtual bool RunsPerception();  // override slot 19, 0x004137C0
    virtual bool RunsAmbientDialog();  // override slot 21, 0x004137C0
    virtual void UpdateCamera(float dt);  // override slot 22, 0x0070B6C0
    virtual void RetargetCamera();  // override slot 24, 0x0070BDF0
    virtual void* IsInTargetingMode();  // override slot 25, 0x0070B4E0
    virtual void SetLodBandEdges();  // override slot 26, 0x0070AB10
    virtual void UpdateCursorShape(float dt);  // override slot 28, 0x0070F600
    virtual void UpdateInputContext();  // override slot 29, 0x00710120
    bool AimObjectValid(unsigned int id, unsigned int arg);  // 0x0070F090
    bool AimRecordValid(AimRecord* record, unsigned char flags);  // 0x0070F030
    static int __stdcall AimRingEffect(int param_1, char param_2);  // 0x0070AB20
    int __stdcall AttackTarget();  // 0x0070B980
    int AttackTargetById(int id);  // 0x0070C970
    void BeginDragSelect();  // 0x0070BDB0
    void BeginScriptTargeting(int a0, float a1, int a2, int a3, int a4, int a5, std::wstring a6);  // 0x0070BB70
    void BeginTargeting(int ability, int caster, int item);  // 0x0070BA30
    bool CanMoveTo(void* param);  // 0x0070C840
    void CastCursorRay();  // 0x0070B590
    void CheckTargeting();  // 0x00711E80
    void ClearAllGlow();  // 0x0070D410
    void ClearCursorLookTarget();  // 0x0070BF00
    void DeliverTargetEvent(int targetId, void* point);  // 0x0070D8D0
    void EndTargeting();  // 0x007113F0
    void FlagSteeringReset();  // 0x0070AB00
    bool ForwardMessageToParty(void* message);
    bool HandleMessage_SelectHostileUnderCursorMessage(void* message);  // 0x00712DE0
    bool HandleMessage_ToggleTacticalCameraMessage(void* message);  // 0x0070B9E0
    GameModeExplore(int a, void* b);  // 0x00713920
    int GetAimTargetType();  // 0x0070ABE0
    static int __stdcall GetHostileTargetOfCreature(void* creature);  // 0x0070F2F0
    int GetHostileTargetOfCreatureId(int id);  // 0x00710B60
    static void GetObjectCursorName(GameObject* volatile obj, ECBase::ECString* out);  // 0x0070CDA0
    static int GetPrimaryActionKind(void* param_1);  // 0x0070CAD0
    static int GetSecondaryActionKind(void* object);  // 0x0070CC50
    int GetTargetingStartObjectId();  // 0x0070C7D0
    bool HandleMessage_ActivateAnalogTargetModeMessage(const ::ActivateAnalogTargetModeMessage& message);  // 0x0070D680
    bool HandleMessage_ActivateLinearTargetModeMessage(void* message);   // body uses the raw parameter  // 0x0070D650
    bool HandleMessage_CameraZoomInMessage(const ::CameraZoomInMessage& message);  // 0x0070BD70
    bool HandleMessage_CameraZoomOutMessage(const ::CameraZoomOutMessage& message);  // 0x0070BD90
    bool HandleMessage_CancelAbilityTargetingMessage(void* message);   // body uses the raw parameter  // 0x00711AC0
    bool HandleMessage_CenterOnMainPartyMemberMessage(const ::CenterOnMainPartyMemberMessage& message);  // 0x0070C0E0
    bool HandleMessage_CenterOnObjectMessage(const ::CenterOnObjectMessage& message);  // 0x0070C140
    bool HandleMessage_CenterOnObjectUnderCursorMessage(const ::CenterOnObjectUnderCursorMessage& message);  // 0x0070C100
    bool HandleMessage_DisableObjectGlowMessage(const ::DisableObjectGlowMessage& message);  // 0x0070D6C0
    bool HandleMessage_EnableObjectGlowMessage(const ::EnableObjectGlowMessage& message);  // 0x0070D6A0
    bool HandleMessage_FocusCameraOnObject(const ::FocusCameraOnObject& message);  // 0x0070B9B0
    bool HandleMessage_HideAllFloatiesMessage(const ::HideAllFloatiesMessage& message);  // 0x0070AAE0
    bool HandleMessage_MoveCharacterToLocationMessage(void* message);   // body uses the raw parameter  // 0x0070C9A0
    bool HandleMessage_PerformAbilityMessage(PerformAbilityMessage* message);   // body uses the raw parameter  // 0x00711B50
    bool HandleMessage_PerformAbilityOnPlayerMessage(void* message);   // body uses the raw parameter  // 0x00711940
    bool HandleMessage_PerformAbilityOnSelectedTargetMessage(void* message);   // body uses the raw parameter  // 0x00711A00
    bool HandleMessage_PerformAbilityOnTargetUnderCursorMessage(void* message);   // body uses the raw parameter  // 0x007116C0
    bool HandleMessage_PerformDefaultActionOnTargetMessage(void* message);   // body uses the raw parameter  // 0x00713350
    bool HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage(void* message);   // body uses the raw parameter  // 0x007132B0
    bool HandleMessage_PerformSecondaryActionOnTargetMessage(void* message);   // body uses the raw parameter  // 0x00713390
    bool HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage(void* message);   // body uses the raw parameter  // 0x00713300
    bool HandleMessage_PerformUseObjectMessage(const ::PerformUseObjectMessage& message);  // 0x0070BC60
    bool HandleMessage_PreMoveCharacterToLocationMessage(const ::PreMoveCharacterToLocationMessage& message);  // 0x0070AAF0
    bool HandleMessage_SelectNextCreatureTargetMessage(void* message);   // body uses the raw parameter  // 0x0070EE10
    bool HandleMessage_SelectNextHostileTargetMessage(const ::SelectNextHostileTargetMessage& message);  // 0x0070F400
    bool HandleMessage_SelectNextUsableObjectMessage(void* message);   // body uses the raw parameter  // 0x0070F500
    bool HandleMessage_SelectPartyMemberUnderCursorMessage(const ::SelectPartyMemberUnderCursorMessage& message);  // 0x0070C0B0
    bool HandleMessage_SelectPreviousCreatureTargetMessage(void* message);   // body uses the raw parameter  // 0x0070EE90
    bool HandleMessage_SelectPreviousHostileTargetMessage(const ::SelectPreviousHostileTargetMessage& message);  // 0x0070F480
    bool HandleMessage_SelectPreviousUsableObjectMessage(void* message);   // body uses the raw parameter  // 0x0070F580
    bool HandleMessage_SetQuickslotMessage(const ::SetQuickslotMessage& message);  // 0x0070BE30
    bool HandleMessage_ShowAllFloatiesMessage(const ::ShowAllFloatiesMessage& message);  // 0x0070AAD0
    bool HandleMessage_TeleportPlayerMessage(const ::TeleportPlayerMessage& message);  // 0x0070EF10
    static int __cdecl IsHostileTargetCandidate(void* object);  // 0x0070EF20
    int MoveTo(int id, const Vector4f* dest, int mode);  // 0x0070BE80
    world::Hit* PickUnderCursor();  // 0x0070EAA0
    static void __stdcall RebuildDragSelection(ECBase::ECDynArray<unsigned int>* list);  // 0x007121E0
    void RefreshObjectGlow();  // 0x0070D2B0
    void RegisterHandler_ActivateAnalogTargetModeMessage();  // 0x0070E600
    void RegisterHandler_ActivateLinearTargetModeMessage();  // 0x0070E570
    void RegisterHandler_CameraZoomInMessage();  // 0x0070DD00
    void RegisterHandler_CameraZoomOutMessage();  // 0x0070DD90
    void RegisterHandler_CancelAbilityTargetingMessage();  // 0x00712150
    void RegisterHandler_CenterOnMainPartyMemberMessage();  // 0x0070E330
    void RegisterHandler_CenterOnObjectMessage();  // 0x0070E450
    void RegisterHandler_CenterOnObjectUnderCursorMessage();  // 0x0070E3C0
    void RegisterHandler_DisableObjectGlowMessage();  // 0x0070E720
    void RegisterHandler_EnableObjectGlowMessage();  // 0x0070E690
    void RegisterHandler_FocusCameraOnObject();  // 0x0070D9A0
    void RegisterHandler_HideAllFloatiesMessage();  // 0x0070DC70
    void RegisterHandler_MoveCharacterToLocationMessage();  // 0x0070DEB0
    void RegisterHandler_PerformAbilityMessage();  // 0x00711F10
    void RegisterHandler_PerformAbilityOnPlayerMessage();  // 0x00711FA0
    void RegisterHandler_PerformAbilityOnSelectedTargetMessage();  // 0x007120C0
    void RegisterHandler_PerformAbilityOnTargetUnderCursorMessage();  // 0x00712030
    void RegisterHandler_PerformDefaultActionOnTargetMessage();  // 0x007135B0
    void RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage();  // 0x00713490
    void RegisterHandler_PerformSecondaryActionOnTargetMessage();  // 0x00713640
    void RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage();  // 0x00713520
    void RegisterHandler_PerformUseObjectMessage();  // 0x0070DB50
    void RegisterHandler_PreMoveCharacterToLocationMessage();  // 0x0070DE20
    void RegisterHandler_SelectHostileUnderCursorMessage();  // 0x00712F00
    void RegisterHandler_SelectNextCharacterMessage();  // 0x0070DA30
    void RegisterHandler_SelectNextCreatureTargetMessage();  // 0x0070F0C0
    void RegisterHandler_SelectNextHostileTargetMessage();  // 0x00710920
    void RegisterHandler_SelectNextUsableObjectMessage();  // 0x00710A40
    void RegisterHandler_SelectPartyMemberIndexMessage();  // 0x0070E060
    void RegisterHandler_SelectPartyMemberUnderCursorMessage();  // 0x0070E210
    void RegisterHandler_SelectPreviousCharacterMessage();  // 0x0070DAC0
    void RegisterHandler_SelectPreviousCreatureTargetMessage();  // 0x0070F150
    void RegisterHandler_SelectPreviousHostileTargetMessage();  // 0x007109B0
    void RegisterHandler_SelectPreviousUsableObjectMessage();  // 0x00710AD0
    void RegisterHandler_SetQuickslotMessage();  // 0x0070E4E0
    void RegisterHandler_ShowAllFloatiesMessage();  // 0x0070DBE0
    void RegisterHandler_ShowPartyPickerMessage();  // 0x0070E2A0
    void RegisterHandler_TeleportPlayerMessage();  // 0x0070F1E0
    void RegisterHandler_ToggleFullPartySelectMessage();  // 0x0070E0F0
    void RegisterHandler_ToggleHoldPartyMessage();  // 0x0070E180
    void RegisterHandler_ToggleRunWalkMessage();  // 0x0070DF40
    void RegisterHandler_ToggleTacticalCameraMessage();  // 0x0070DFD0
    void ResetAbilityTargeting();  // 0x0070AB60
    static void __stdcall SetDragSelectHighlight(ECBase::ECDynArray<unsigned int>* param_1, unsigned char param_2);  // 0x0070C900
    static void __stdcall SetHoverObject(int param_1);  // 0x0070C040
    void TeleportPlayerToCursor();  // 0x0070D490
    void UpdateAim();  // 0x00710F80
    void UpdateCursor();  // 0x0070F270
    void UpdateDragSelect();  // 0x00712450
    void UpdateHighlightedObject();  // 0x0070D6E0
    void UpdateHoverObject();  // 0x0070D170
    void UpdateInteractionMarkers();  // 0x0070D340
    void UpdatePartyFollowers();  // 0x0070C020
    void UpdatePlayerSteering(float dt);  // 0x0070BE60
    void UpdateSelectedTargetMarker();  // 0x00712700
    void UseAbility(int a, int b, int c, int d, int e);  // 0x00711680
    bool ValidTarget(void* t, int flags);  // 0x0070D550
    // void * GameModeExplore(void*src);  // 0x0070C5A0 (signature not declarable here)
    void SelectTarget(int param_1);  // 0x0070D030
    void AutoLevelUpParty();  // 0x0070D760

    char pad_0084[0xC];  // +0x84 nothing proves a field here
    int unk90;  // +0x90
    int unk94;  // +0x94
    char pad_0098[0x4];  // +0x98 nothing proves a field here
    ObjectId cursorLookTarget;  // +0x9C structs.csv
    Math::Vector4f lastMoveDestination;  // +0xA0 structs.csv
    int cursorLookDelay;  // +0xB0 structs.csv
    int unkB4;  // +0xB4
    int unkB8;  // +0xB8
    ObjectId controlledAttackTarget;  // +0xBC structs.csv
    float unkC0;  // +0xC0
    unsigned char unkC4;  // +0xC4
    char pad_00C5[0x3];  // +0xC5 nothing proves a field here
    float unkC8;  // +0xC8
    ObjectId cursorObject;  // +0xCC structs.csv
    world::Hit* cursorHit;  // +0xD0 structs.csv
    bool groundWalkable;  // +0xD4
    char pad_00D5[0xB];  // +0xD5 nothing proves a field here
    char hits[1536];  // +0xE0, type world::Hit[32] has no real header yet: bytes
    int hitCount;  // +0x6E0 structs.csv
    float pickTimer;  // +0x6E4
    ObjectId lastPickedObject;  // +0x6E8 structs.csv
    int unk6EC;  // +0x6EC
    ObjectId highlightedObject;  // +0x6F0 structs.csv
    char pad_06F4[0xC];  // +0x6F4 to the end, nothing proves a field

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::ActivateAnalogTargetModeMessage& message);
    bool HandleMessage(const ::ActivateLinearTargetModeMessage& message);
    bool HandleMessage(const ::CameraZoomInMessage& message);
    bool HandleMessage(const ::CameraZoomOutMessage& message);
    bool HandleMessage(const ::CancelAbilityTargetingMessage& message);
    bool HandleMessage(const ::CenterOnMainPartyMemberMessage& message);
    bool HandleMessage(const ::CenterOnObjectMessage& message);
    bool HandleMessage(const ::CenterOnObjectUnderCursorMessage& message);
    bool HandleMessage(const ::DisableObjectGlowMessage& message);
    bool HandleMessage(const ::EnableObjectGlowMessage& message);
    bool HandleMessage(const ::FocusCameraOnObject& message);
    bool HandleMessage(const ::HideAllFloatiesMessage& message);
    bool HandleMessage(const ::MoveCharacterToLocationMessage& message);
    bool HandleMessage(const ::PerformAbilityMessage& message);
    bool HandleMessage(const ::PerformAbilityOnPlayerMessage& message);
    bool HandleMessage(const ::PerformAbilityOnSelectedTargetMessage& message);
    bool HandleMessage(const ::PerformAbilityOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformDefaultActionOnTargetMessage& message);
    bool HandleMessage(const ::PerformPrimaryActionOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformSecondaryActionOnTargetMessage& message);
    bool HandleMessage(const ::PerformSecondaryActionOnTargetUnderCursorMessage& message);
    bool HandleMessage(const ::PerformUseObjectMessage& message);
    bool HandleMessage(const ::PreMoveCharacterToLocationMessage& message);
    bool HandleMessage(const ::SelectHostileUnderCursorMessage& message);
    bool HandleMessage(const ::SelectNextCharacterMessage& message);
    bool HandleMessage(const ::SelectNextCreatureTargetMessage& message);
    bool HandleMessage(const ::SelectNextHostileTargetMessage& message);
    bool HandleMessage(const ::SelectNextUsableObjectMessage& message);
    bool HandleMessage(const ::SelectPartyMemberIndexMessage& message);
    bool HandleMessage(const ::SelectPartyMemberUnderCursorMessage& message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage& message);
    bool HandleMessage(const ::SelectPreviousCreatureTargetMessage& message);
    bool HandleMessage(const ::SelectPreviousHostileTargetMessage& message);
    bool HandleMessage(const ::SelectPreviousUsableObjectMessage& message);
    bool HandleMessage(const ::SetQuickslotMessage& message);
    bool HandleMessage(const ::ShowAllFloatiesMessage& message);
    bool HandleMessage(const ::ShowPartyPickerMessage& message);
    bool HandleMessage(const ::TeleportPlayerMessage& message);
    bool HandleMessage(const ::ToggleFullPartySelectMessage& message);
    bool HandleMessage(const ::ToggleHoldPartyMessage& message);
    bool HandleMessage(const ::ToggleRunWalkMessage& message);
    bool HandleMessage(const ::ToggleTacticalCameraMessage& message);
};
typedef char GameModeExplore_off_unk90[offsetof(GameModeExplore, unk90) == 0x90 ? 1 : -1];
typedef char GameModeExplore_off_unk94[offsetof(GameModeExplore, unk94) == 0x94 ? 1 : -1];
typedef char GameModeExplore_off_cursorLookTarget[offsetof(GameModeExplore, cursorLookTarget) == 0x9C ? 1 : -1];
typedef char GameModeExplore_off_lastMoveDestination[offsetof(GameModeExplore, lastMoveDestination) == 0xA0 ? 1 : -1];
typedef char GameModeExplore_off_cursorLookDelay[offsetof(GameModeExplore, cursorLookDelay) == 0xB0 ? 1 : -1];
typedef char GameModeExplore_off_unkB4[offsetof(GameModeExplore, unkB4) == 0xB4 ? 1 : -1];
typedef char GameModeExplore_off_unkB8[offsetof(GameModeExplore, unkB8) == 0xB8 ? 1 : -1];
typedef char GameModeExplore_off_controlledAttackTarget[offsetof(GameModeExplore, controlledAttackTarget) == 0xBC ? 1 : -1];
typedef char GameModeExplore_off_unkC0[offsetof(GameModeExplore, unkC0) == 0xC0 ? 1 : -1];
typedef char GameModeExplore_off_unkC4[offsetof(GameModeExplore, unkC4) == 0xC4 ? 1 : -1];
typedef char GameModeExplore_off_unkC8[offsetof(GameModeExplore, unkC8) == 0xC8 ? 1 : -1];
typedef char GameModeExplore_off_cursorObject[offsetof(GameModeExplore, cursorObject) == 0xCC ? 1 : -1];
typedef char GameModeExplore_off_cursorHit[offsetof(GameModeExplore, cursorHit) == 0xD0 ? 1 : -1];
typedef char GameModeExplore_off_groundWalkable[offsetof(GameModeExplore, groundWalkable) == 0xD4 ? 1 : -1];
typedef char GameModeExplore_off_hits[offsetof(GameModeExplore, hits) == 0xE0 ? 1 : -1];
typedef char GameModeExplore_off_hitCount[offsetof(GameModeExplore, hitCount) == 0x6E0 ? 1 : -1];
typedef char GameModeExplore_off_pickTimer[offsetof(GameModeExplore, pickTimer) == 0x6E4 ? 1 : -1];
typedef char GameModeExplore_off_lastPickedObject[offsetof(GameModeExplore, lastPickedObject) == 0x6E8 ? 1 : -1];
typedef char GameModeExplore_off_unk6EC[offsetof(GameModeExplore, unk6EC) == 0x6EC ? 1 : -1];
typedef char GameModeExplore_off_highlightedObject[offsetof(GameModeExplore, highlightedObject) == 0x6F0 ? 1 : -1];
typedef char GameModeExplore_size_check[sizeof(GameModeExplore) == 0x700 ? 1 : -1];
