#pragma once
#include "NoWinClassMacros.h"
// GameModePartyPicker: a GameMode (sizeof 0x1B0). Drafted by
// tools/gen_headers.py from the matched files.
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GameMode.h"
#include "Math/Vector3.h"
#include <vector>
#include <stddef.h>
class CCCreature;
class CCWayPoint;
class CameraRig;

namespace Messages
{
class ClassInfo;
}
class ClearPartyPickerMessage;
class ExitPartyPickerMessage;
class PanCameraLeftMessage;
class PanCameraRightMessage;
class SelectPartyMemberUnderCursorMessage;
class SubmitPartyChangesMessage;
class UnselectPartyMemberMessage;

class GameModePartyPicker : public GameMode
{
  public:
    // One party member on the stage (0x34 bytes; the exe allocates/zeroes 0x34
    // per entry).
    class StageEntry
    {
      public:
        StageEntry();                                                                                   // 0x00765360
        StageEntry(unsigned int creatureId, CCCreature *c, int s, bool isHero, int key, int st, int v); // 0x00765390
        ~StageEntry();                                                                                  // 0x007653E0
        void EndEffect(char immediate);                                                                 // 0x00765400
        void SetTint(Vector3 color,
                     float amount); // 0x00765470 (RefreshTint 0x00765830 copies the
                                    // 12-byte colour onto the stack)
        void RefreshTint();         // 0x00765830
        void Refresh();             // 0x00765950
        void Update(float dt);      // 0x00765880
        void PlaceEffect();         // 0x00765F90
        unsigned int creature;      // +0x0
        CCCreature *clone;          // +0x4
        int state;                  // +0x8
        int sortKey;                // +0xC
        bool isLeader;              // +0x10
        char pad_0011[0x3];         // +0x11
        int addAnimation;           // +0x14
        int removeAnimation;        // +0x18
        int addSound;               // +0x1C
        int removeSound;            // +0x20
        int slot;                   // +0x24
        int stature;                // +0x28
        int vfx;                    // +0x2C
        int vfxHandle;              // +0x30
    };
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();              // override slot 0, 0x0076AAF0
    virtual SmartData::SmartObject *Clone();                  // override slot 1, 0x0076C6B0
    virtual int RegisterClass();                              // override slot 2, 0x0076AB20
    virtual void RegisterMessageHandlers();                   // override slot 3, 0x00769750
    virtual ~GameModePartyPicker();                           // override slot 4, 0x0076AE40
    virtual void Enter();                                     // override slot 6, 0x0076CF40
    virtual void Leave(int arg);                              // override slot 7, 0x0076BEC0
    virtual void Update(float dt);                            // override slot 8, 0x0076C720
    virtual bool IsFinished();                                // override slot 11, 0x0076AAB0
    virtual bool RunsWorld();                                 // override slot 18, 0x005C5E80
    void ApplyPartyChanges();                                 // 0x00766C10
    CCCreature *CreateStageClone(CCCreature *sourceCreature); // 0x007662A0
    void DeselectEntry(StageEntry *entry);                    // 0x007661B0
    GameModePartyPicker(const GameModePartyPicker &other);    // 0x0076B8A0
    GameModePartyPicker(int a, void *b);                      // 0x0076BAB0
    void GatherStageMarks();                                  // 0x0076CC90
    bool HandleMessage_ClearPartyPickerMessage(void *msg);    // body uses the raw parameter  // 0x00767230
    bool HandleMessage_ExitPartyPickerMessage(const ::ExitPartyPickerMessage &message); // 0x00765960
    bool HandleMessage_PanCameraLeftMessage(void *msg);                // body uses the raw parameter  // 0x00765990
    bool HandleMessage_PanCameraRightMessage(void *msg);               // body uses the raw parameter  // 0x007659E0
    bool HandleMessage_SelectPartyMemberUnderCursorMessage(void *msg); // body uses the raw parameter  // 0x00768AE0
    bool HandleMessage_SubmitPartyChangesMessage(void *msg);           // body uses the raw parameter  // 0x00767060
    StageEntry *PickEntryUnderCursor();                                // 0x007675B0
    void BuildEntries();                                               // 0x0076C170
    void SortAndPlaceEntries();                                        // 0x0076AE90
    void ReadEntryRows();                                              // 0x00767830
    static void __fastcall RedrawMouseOverTint(StageEntry *entry);     // 0x007658E0
    static Vector3 s_mouseOverTint;                                    // 0x00C3759C
    static float s_selectSoundCooldownSeconds;                         // 0x00C0D718
    void RegisterHandler_ClearPartyPickerMessage();                    // 0x00767BF0
    void RegisterHandler_ExitPartyPickerMessage();                     // 0x00766570
    void RegisterHandler_PanCameraLeftMessage();                       // 0x00766600
    void RegisterHandler_PanCameraRightMessage();                      // 0x00766680
    void RegisterHandler_SelectPartyMemberUnderCursorMessage();        // 0x00768C10
    void RegisterHandler_SubmitPartyChangesMessage();                  // 0x00767AD0
    void RegisterHandler_UnselectPartyMemberMessage();                 // 0x00767B60
    void SelectEntry(StageEntry *entry);                               // 0x00766040
    void SetOpeningPoses();                                            // 0x00766AB0
    void SetStageCamera();                                             // 0x007672C0

    void *stageScene;                       // +0x84
    ECBase::ECDynArray<StageEntry> entries; // +0x88 (s_default 0x00C375A8; entriesBegin +0x8C, entriesEnd
                                            // +0x90)
    bool finished;                          // +0x98
    char pad_0099[0x3];                     // +0x99 nothing proves a field here
    StageEntry *hoveredEntry;               // +0x9C structs.csv
    bool showing;                           // +0xA0
    bool leaving;                           // +0xA1
    short chosenCount;                      // +0xA2 structs.csv
    char pad_00A4[0xC];                     // +0xA4 nothing proves a field here
    float savedCameraPosX;                  // +0xB0
    float savedCameraPosY;                  // +0xB4
    float savedCameraPosZ;                  // +0xB8
    float savedCameraPosW;                  // +0xBC
    float savedCameraOrientationX;          // +0xC0
    float savedCameraOrientationY;          // +0xC4
    float savedCameraOrientationZ;          // +0xC8
    float savedCameraOrientationW;          // +0xCC
    float savedCameraFov;                   // +0xD0
    float phaseTimer;                       // +0xD4
    double lastSoundTime;                   // +0xD8
    CCWayPoint *scratchWaypoint;            // +0xE0
    ECBase::ECDynArray<CCWayPoint *> v0e4;  // +0xE4 (GatherStageMarks sorts the waypoints by tag)
    ECBase::ECDynArray<CCWayPoint *> v0f4;  // +0xF4
    ECBase::ECDynArray<CCWayPoint *> v104;  // +0x104
    ECBase::ECDynArray<CCWayPoint *> v114;  // +0x114
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                         ObjectIDArrayMemberLookup>
        selectedPartyMember;                                     // +0x124 (destructor 0x00631910)
    SmartData::Attribute<ECBase::ECString> mouseOverName;        // +0x140 structs.csv
    SmartData::Attribute<ECBase::ECString> mouseOverDescription; // +0x168 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int> >,
                         SmartData::IndexedMemberLookup>
        lockedPartyMembers; // +0x190 (destructor 0x0076A100)
    char pad_01AC[0x4];     // +0x1AC to the end, nothing proves a field

    bool HandleMessage_UnselectPartyMemberMessage(const ::UnselectPartyMemberMessage &message); // 0x00767100

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::ClearPartyPickerMessage &message);
    bool HandleMessage(const ::ExitPartyPickerMessage &message);
    bool HandleMessage(const ::PanCameraLeftMessage &message);
    bool HandleMessage(const ::PanCameraRightMessage &message);
    bool HandleMessage(const ::SelectPartyMemberUnderCursorMessage &message);
    bool HandleMessage(const ::SubmitPartyChangesMessage &message);
    bool HandleMessage(const ::UnselectPartyMemberMessage &message);
};
typedef char GameModePartyPicker_off_stageScene[offsetof(GameModePartyPicker, stageScene) == 0x84 ? 1 : -1];
typedef char GameModePartyPicker_off_entries[offsetof(GameModePartyPicker, entries) == 0x88 ? 1 : -1];
typedef char GameModePartyPicker_off_finished[offsetof(GameModePartyPicker, finished) == 0x98 ? 1 : -1];
typedef char GameModePartyPicker_off_hoveredEntry[offsetof(GameModePartyPicker, hoveredEntry) == 0x9C ? 1 : -1];
typedef char GameModePartyPicker_off_showing[offsetof(GameModePartyPicker, showing) == 0xA0 ? 1 : -1];
typedef char GameModePartyPicker_off_leaving[offsetof(GameModePartyPicker, leaving) == 0xA1 ? 1 : -1];
typedef char GameModePartyPicker_off_chosenCount[offsetof(GameModePartyPicker, chosenCount) == 0xA2 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraPosX[offsetof(GameModePartyPicker, savedCameraPosX) == 0xB0 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraPosY[offsetof(GameModePartyPicker, savedCameraPosY) == 0xB4 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraPosZ[offsetof(GameModePartyPicker, savedCameraPosZ) == 0xB8 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraPosW[offsetof(GameModePartyPicker, savedCameraPosW) == 0xBC ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraOrientationX
    [offsetof(GameModePartyPicker, savedCameraOrientationX) == 0xC0 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraOrientationY
    [offsetof(GameModePartyPicker, savedCameraOrientationY) == 0xC4 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraOrientationZ
    [offsetof(GameModePartyPicker, savedCameraOrientationZ) == 0xC8 ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraOrientationW
    [offsetof(GameModePartyPicker, savedCameraOrientationW) == 0xCC ? 1 : -1];
typedef char GameModePartyPicker_off_savedCameraFov[offsetof(GameModePartyPicker, savedCameraFov) == 0xD0 ? 1 : -1];
typedef char GameModePartyPicker_off_phaseTimer[offsetof(GameModePartyPicker, phaseTimer) == 0xD4 ? 1 : -1];
typedef char GameModePartyPicker_off_lastSoundTime[offsetof(GameModePartyPicker, lastSoundTime) == 0xD8 ? 1 : -1];
typedef char GameModePartyPicker_off_scratchWaypoint[offsetof(GameModePartyPicker, scratchWaypoint) == 0xE0 ? 1 : -1];
typedef char GameModePartyPicker_off_v0e4[offsetof(GameModePartyPicker, v0e4) == 0xE4 ? 1 : -1];
typedef char GameModePartyPicker_off_v0f4[offsetof(GameModePartyPicker, v0f4) == 0xF4 ? 1 : -1];
typedef char GameModePartyPicker_off_v104[offsetof(GameModePartyPicker, v104) == 0x104 ? 1 : -1];
typedef char GameModePartyPicker_off_v114[offsetof(GameModePartyPicker, v114) == 0x114 ? 1 : -1];
typedef char
    GameModePartyPicker_off_selectedPartyMember[offsetof(GameModePartyPicker, selectedPartyMember) == 0x124 ? 1 : -1];
typedef char GameModePartyPicker_off_mouseOverName[offsetof(GameModePartyPicker, mouseOverName) == 0x140 ? 1 : -1];
typedef char
    GameModePartyPicker_off_mouseOverDescription[offsetof(GameModePartyPicker, mouseOverDescription) == 0x168 ? 1 : -1];
typedef char
    GameModePartyPicker_off_lockedPartyMembers[offsetof(GameModePartyPicker, lockedPartyMembers) == 0x190 ? 1 : -1];
typedef char GameModePartyPicker_size_check[sizeof(GameModePartyPicker) == 0x1B0 ? 1 : -1];
typedef char GameModePartyPicker_StageEntry_size[sizeof(GameModePartyPicker::StageEntry) == 0x34 ? 1 : -1];
typedef char
    GameModePartyPicker_StageEntry_off_isLeader[offsetof(GameModePartyPicker::StageEntry, isLeader) == 0x10 ? 1 : -1];
typedef char
    GameModePartyPicker_StageEntry_off_vfxHandle[offsetof(GameModePartyPicker::StageEntry, vfxHandle) == 0x30 ? 1 : -1];
