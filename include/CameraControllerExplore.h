#pragma once
// sizeof 0x1D0 (structs.csv / matched files).
#include "Math/SineFade.h"
#include "Math/Vector4f.h"
#include "Camera/VectorEase.h"
#include "EC/ChunkViewer.h"
#include "CameraControllerBase.h"
#include <stddef.h>
#include <ECBase/ECDynArray.h>
class CCObject;
class CameraRig;
class CCCreature;
// Each entry pairs an active party creature with its selection state.
struct ActivePartyMember
{
    CCCreature *creature;
    bool selected;
};

class ActivePartyList : public ECBase::ECDynArray<ActivePartyMember *>
{
  public:
    // The address library calls this constructor CollectActivePartyMembers.
    ActivePartyList();
    // 0x00770FA0: deletes the members, then the array's own out-of-line destructor (0x0046C760).
    ~ActivePartyList();
};

class CameraControllerExplore : public CameraControllerBase
{
  public:
    typedef ECBase::ECDynArray<ActivePartyMember *> PartyMembers;

    virtual void OnTargetChanged(CCObject *target,
                                 CCObject *p2);                 // override slot 0, 0x007709B0
    virtual void OnZoomChanged(float zoom);                 // override slot 1, 0x0076FAA0
    virtual bool IsTacticalCamera();                        // override slot 2, 0x0076EF50
    virtual bool IsTacticalView();                          // override slot 3, 0x0076EF10
    virtual ~CameraControllerExplore();                     // 0x0076EF00 (slot 4 uses the scalar
                                                            // deleting destructor at 0076FA80)
    virtual void SyncZoomToScene();                         // override slot 5, 0x0076FD70
    virtual void vf18();                                    // override slot 6, 0x0076EA10
    virtual void Update(float dt);                          // override slot 7, 0x007714B0
    virtual void SnapToTarget();                            // override slot 8, 0x0076FCE0
    virtual void ResetBehind();                             // override slot 9, 0x00770FF0
    virtual ECBase::ECString GetModeName();                 // override slot 11, 0x0076EF20
    virtual Vector3f GetFocus() const;                      // override slot 12, 0x0076EC30
    virtual Math::Vector4f *GetPivotOffset(Math::Vector4f *out);            // override slot 13, 0x0076F640
    virtual bool IsCameraAboveRoofCutoff();                 // override slot 14, 0x0076F6E0
    virtual bool vf3C();                                    // slot 15, folded with IsTacticalCamera (0076EF50)
    virtual bool vf44();                                    // slot 17, folded with IsTacticalCamera (0076EF50)
    virtual bool IsPanDragging();                           // override slot 18, 0x0076EF60
    virtual void SendCameraTelemetry();                     // override slot 19, 0x0076EC50
    void ApplyOrbit();                                      // 0x0076EFA0
    void BeginFocusEase(CCObject *param1, CCObject *from);  // 0x007707D0
    CameraControllerExplore(CameraRig *sceneCamera);        // 0x0076F890
    void ClearPan();                                        // 0x0076EC00
    void EaseFocusBackToTarget(CCObject *target);           // 0x0076F470
    void EaseTacticalHeight(float dt, PartyMembers *party); // 0x00770030
    Math::Vector4f *GetFocusOffset(Math::Vector4f *out);    // 0x0076EBB0
    float GetRoofCutoffHeight();                            // 0x0076FD30
    float GetViewBlend(int towardTactical);                 // 0x0076EAB0
    bool IsHostileTargetInCentre(CCCreature *leader,
                                 PartyMembers *party); // 0x00770A10
    bool IsTacticalViewClear(bool wide);               // 0x0076F380
    bool PanClearsLevel(const Math::Vector4f *pos);    // 0x0076F420
    void ReleaseBlockedTactical();                     // 0x0076FBC0
    void SetPitchFromZoom();                           // 0x0076F550
    void SetPitchLockForView();                        // 0x0076EA90
    void StepFocusEase(float dt, CCObject *target);    // 0x0076FB60
    void TacticalStep(float dt, CCCreature *target,
                      PartyMembers *party); // 0x00771060
    void UpdateCollisionMode();             // 0x0076F0B0
    void UpdateFieldOfView();               // 0x0076F120
    void UpdatePitch(float dt);             // 0x0076F1B0
    void UpdateRoofFade(bool immediate);    // 0x0076F5A0
    void UpdateFocus(float dt);             // 0x00771250
    void UpdateUsageStats(float dt);        // 0x0076F750
    void UpdateViewSwitch(float dt);        // 0x0076FBF0
    unsigned char ObjectScreenPosition(CCObject *object,
                                       const Math::Vector4f *offset); // 0x0076EBE0: IsObjectOnScreen's result
    bool PartyInView(CCObject *obj, PartyMembers *party,
                     Math::Vector4f *offset);                     // 0x00770230
    void PullToParty(float dt, bool inView, PartyMembers *party); // 0x0076FDD0
    void KeepInView(CCCreature *leader, PartyMembers *party);       // 0x00770BB0

    struct PanInput
    {
        int x;
        int y;
        char directional;
    };
    void PlayerPan(float dt, PanInput *input, CCObject *target,
                   PartyMembers *party); // 0x007703F0

    static float s_sidewaysFocusFactor; // 0x00C379A0
    static float s_closeViewZoom;
    static float s_closeFieldOfView;
    static float s_tacticalFieldOfView;
    static float s_tacticalPitchDegrees;
    static float s_closeViewPitchDegrees;
    static float s_roofFadeSeconds;
    static float s_wheelStepScale;
    static float g_closeDistance;
    static float g_farDistance;
    static float s_focusEaseSeconds;     // 0x00C0E044
    static float s_focusEaseMinSeconds;  // 0x00C0E048
    static float s_focusEaseMaxDistance; // 0x00C0E04C
    static float s_closePitchEaseSeconds;
    static float s_arrowPanSpeed;
    static float s_inViewMargin;
    static float s_tacticalPivotHeight;
    static float s_keepInViewMarginFraction;
    static float s_hostileInCentreMarginFraction;
    static float s_tacticalHeightKeepFraction;
    static float s_pullRate;
    static float s_tacticalHeightEaseSeconds;
    static float s_closeViewMinPitchDegrees;
    static float s_closeViewMaxPitchDegrees;

    struct Point2i
    {
        Point2i() : x(0), y(0)
        {
        }
        Point2i(int px, int py) : x(px), y(py)
        {
        }
        int x;
        int y;
    };
    static Point2i s_noPanDragPoint;

    // +0x0..0x70: CameraControllerBase
    Math::Vector4f focus;              // +0x70
    Math::Vector4f targetLastPosition; // +0x80
    int tacticalViewFlag;              // +0x90 structs.csv
    float closePitchDegrees;           // +0x94
    float keptPitchDegrees;            // +0x98
    unsigned char roofFadeOn;          // +0x9C structs.csv
    unsigned char roomLevel;           // +0x9D structs.csv
    unsigned char tacticalBlocked;     // +0x9E structs.csv
    char pad_009F[0x1];                // +0x9F nothing proves a field here
    float roofCutoffHeight;            // +0xA0
    char pad_00A4[0xC];                // +0xA4 nothing proves a field here
    EC::ChunkViewer viewer;            // +0xB0
    Point2i panDragAnchor;             // +0xE0
    float partyHeight;                 // +0xE8
    float pullSpeed;                   // +0xEC
    Math::Vector4f dragPanOffset;      // +0xF0
    Math::Vector4f panOffset;          // +0x100
    Math::Vector4f flatForward;        // +0x110
    Math::Vector4f flatRight;          // +0x120
    Camera::VectorEase focusEase;      // +0x130
    Math::SineFade heightRamp;         // +0x190 structs.csv
    float usageTimer;                  // +0x1B0
    float usageZoomSum;                // +0x1B4
    unsigned usageCloseSeconds;        // +0x1B8
    unsigned usageTacticalSeconds;     // +0x1BC
    char pad_01C0[0x4];                // +0x1C0 nothing proves a field here
    unsigned usageSeconds;             // +0x1C4
    char pad_01C8[0x8];                // +0x1C8 to the end, nothing proves a field
};
typedef char CameraControllerExplore_size[sizeof(CameraControllerExplore) == 0x1D0 ? 1 : -1];
typedef char CameraControllerExplore_off_focus[offsetof(CameraControllerExplore, focus) == 0x70 ? 1 : -1];
typedef char
    CameraControllerExplore_off_targetLastPosition[offsetof(CameraControllerExplore, targetLastPosition) == 0x80 ? 1
                                                                                                                 : -1];
typedef char
    CameraControllerExplore_off_tacticalViewFlag[offsetof(CameraControllerExplore, tacticalViewFlag) == 0x90 ? 1 : -1];
typedef char CameraControllerExplore_off_closePitchDegrees[offsetof(CameraControllerExplore, closePitchDegrees) == 0x94
                                                               ? 1
                                                               : -1];
typedef char
    CameraControllerExplore_off_keptPitchDegrees[offsetof(CameraControllerExplore, keptPitchDegrees) == 0x98 ? 1 : -1];
typedef char CameraControllerExplore_off_roofFadeOn[offsetof(CameraControllerExplore, roofFadeOn) == 0x9C ? 1 : -1];
typedef char CameraControllerExplore_off_roomLevel[offsetof(CameraControllerExplore, roomLevel) == 0x9D ? 1 : -1];
typedef char
    CameraControllerExplore_off_tacticalBlocked[offsetof(CameraControllerExplore, tacticalBlocked) == 0x9E ? 1 : -1];
typedef char
    CameraControllerExplore_off_roofCutoffHeight[offsetof(CameraControllerExplore, roofCutoffHeight) == 0xA0 ? 1 : -1];
typedef char CameraControllerExplore_off_viewer[offsetof(CameraControllerExplore, viewer) == 0xB0 ? 1 : -1];
typedef char
    CameraControllerExplore_off_panDragAnchor[offsetof(CameraControllerExplore, panDragAnchor) == 0xE0 ? 1 : -1];
typedef char CameraControllerExplore_off_partyHeight[offsetof(CameraControllerExplore, partyHeight) == 0xE8 ? 1 : -1];
typedef char CameraControllerExplore_off_pullSpeed[offsetof(CameraControllerExplore, pullSpeed) == 0xEC ? 1 : -1];
typedef char
    CameraControllerExplore_off_dragPanOffset[offsetof(CameraControllerExplore, dragPanOffset) == 0xF0 ? 1 : -1];
typedef char CameraControllerExplore_off_panOffset[offsetof(CameraControllerExplore, panOffset) == 0x100 ? 1 : -1];
typedef char CameraControllerExplore_off_flatForward[offsetof(CameraControllerExplore, flatForward) == 0x110 ? 1 : -1];
typedef char CameraControllerExplore_off_flatRight[offsetof(CameraControllerExplore, flatRight) == 0x120 ? 1 : -1];
typedef char CameraControllerExplore_off_focusEase[offsetof(CameraControllerExplore, focusEase) == 0x130 ? 1 : -1];
typedef char CameraControllerExplore_off_heightRamp[offsetof(CameraControllerExplore, heightRamp) == 0x190 ? 1 : -1];
typedef char CameraControllerExplore_off_usageTimer[offsetof(CameraControllerExplore, usageTimer) == 0x1B0 ? 1 : -1];
typedef char
    CameraControllerExplore_off_usageZoomSum[offsetof(CameraControllerExplore, usageZoomSum) == 0x1B4 ? 1 : -1];
typedef char CameraControllerExplore_off_usageCloseSeconds[offsetof(CameraControllerExplore, usageCloseSeconds) == 0x1B8
                                                               ? 1
                                                               : -1];
typedef char CameraControllerExplore_off_usageTacticalSeconds
    [offsetof(CameraControllerExplore, usageTacticalSeconds) == 0x1BC ? 1 : -1];
typedef char
    CameraControllerExplore_off_usageSeconds[offsetof(CameraControllerExplore, usageSeconds) == 0x1C4 ? 1 : -1];
