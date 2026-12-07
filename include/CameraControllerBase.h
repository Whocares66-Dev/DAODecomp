#pragma once
// Drafted by tools/gen_headers.py for CameraControllerBase: verify and fix;
// every line is from what matched files prove.
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
typedef unsigned int ObjectId;
#include <stddef.h>
class CCObject;
class CameraRig;
class CCCreature;
namespace Math
{
class Vector4f;
}

class CameraControllerBase
{
  public:
    virtual void OnTargetChanged(CCObject *target,
                                 CCObject *p2) = 0;          // new slot 0, 0x008E17D6
    virtual void OnZoomChanged(float param_1);           // new slot 1, 0x007EE680
    virtual bool IsTacticalCamera();                     // new slot 2, 0x005C5E80
    virtual bool IsTacticalView();                       // new slot 3, 0x005C5E80
    virtual ~CameraControllerBase();                     // new slot 4, 0x007EEA50
    virtual void SyncZoomToScene();                      // new slot 5, 0x007EE980
    virtual void vf18();                                 // new slot 6, 0x005BDCF0
    virtual void Update(float dt);                       // new slot 7, 0x007EEB70
    virtual void SnapToTarget();                         // new slot 8, 0x005BDCF0
    virtual void ResetBehind();                          // new slot 9, 0x007EE9A0
    virtual void vf28(int a, int b);                     // new slot 10, 0x00738C90
    virtual ECBase::ECString GetModeName() = 0;          // new slot 11, 0x008E17D6
    virtual Vector3f GetFocus() const = 0;               // new slot 12, 0x008E17D6
    virtual Math::Vector4f *GetPivotOffset(Math::Vector4f *out);        // new slot 13, 0x007EDC40
    virtual bool IsCameraAboveRoofCutoff();              // new slot 14, 0x005C5E80
    virtual bool vf3C();                                 // new slot 15, 0x005C5E80 (slot name unproven; exe
                                                         // target is the shared ReturnFalse)
    virtual bool vf40();                                 // new slot 16, Stub::ReturnTrue 0x004137C0
    virtual bool vf44();                                 // new slot 17, 0x005C5E80
    virtual bool IsPanDragging();                        // new slot 18, 0x005C5E80
    virtual void SendCameraTelemetry();                  // new slot 19, 0x005BDCF0
    void AddWheelZoomIn();                               // 0x007EDB60
    void AddWheelZoomOut();                              // 0x007EDB90
    void ApplyZoomDelta(float delta);                    // 0x007EDBD0
    CameraControllerBase(CameraRig *param_1);            // 0x007EE9B0
    void ClearWheelAccumulator();                        // 0x007EDBC0
    CCCreature *FindCreature(unsigned int id);           // 0x007EE810
    Math::Vector4f *GetCameraPlace(Math::Vector4f *out); // 0x007EE8F0
    float GetNormalizedZoom();                           // 0x007EE7D0
    Math::Vector4f *GetOrbitOffset(Math::Vector4f *out); // 0x007EDC10
    float GetZoomRange();                                // 0x007EE750
    float NormalizeZoom(float zoom);                     // 0x007EE770
    __declspec(noalias) void ReadInput(float *yaw, float *pitch, float *zoom, float dt, unsigned int *horizontal,
                                       int *vertical,
                                       char *directional);      // 0x007EDC60
    void SetObjectFollowed(unsigned int objectId, bool follow); // 0x007EED00
    void SetTarget(unsigned int id);                            // 0x007EE840
    void TurnBehind(unsigned int id);                           // 0x007EE880
    void UpdateTargetHeight(float dt);                          // 0x007EEA70
    float Zoom();                                               // 0x007EE7E0

    static float s_inputCurveGainA; // 0x00C11C28
    static float s_inputCurveGainB; // 0x00C11C2C
    static const float s_noTargetHeight;

  private:
    bool ReadCreatureHeight(unsigned int target, float &height);

  public:
    CameraRig *rig;                                // +0x4
    ObjectId targetId;                             // +0x8 structs.csv
    float farRadius;                               // +0xC
    int lookLatched;                               // +0x10
    float lookLatchTime;                           // +0x14
    int lookLatchSum;                              // +0x18
    float closeRadius;                             // +0x1C
    float closePitch;                              // +0x20
    unsigned char field24;                         // +0x24
    unsigned char resetPending;                    // +0x25 structs.csv
    unsigned char blocked;                         // +0x26 structs.csv
    unsigned char unk27;                           // +0x27
    float field_0x28;                              // +0x28
    float targetHeight;                            // +0x2C
    float field30;                                 // +0x30
    Core::ListQueue<unsigned int> followedObjects; // +0x34
    int wheelNotches;                              // +0x44
    float zoomSetting;                             // +0x48
    float zoomStep;                                // +0x4C
    float scriptZoomTarget;                        // +0x50
    float field54;                                 // +0x54
    unsigned char targetChanged;                   // +0x58 structs.csv
    unsigned char lastInputAnalog;                 // +0x59 structs.csv
    unsigned char unk5a;                           // +0x5A
    unsigned char unk5b;                           // +0x5B
    int pitchLock;                                 // +0x5C
    unsigned char hadInput;                        // +0x60 structs.csv
    unsigned char unk61;                           // +0x61
    unsigned char unk62;                           // +0x62
    unsigned char unk63;                           // +0x63
    float zoomLeast;                               // +0x64
    float zoomMost;                                // +0x68
    float keyTurnRate;                             // +0x6C
};
typedef char CameraControllerBase_off_rig[offsetof(CameraControllerBase, rig) == 0x4 ? 1 : -1];
typedef char CameraControllerBase_off_targetId[offsetof(CameraControllerBase, targetId) == 0x8 ? 1 : -1];
typedef char CameraControllerBase_off_farRadius[offsetof(CameraControllerBase, farRadius) == 0xC ? 1 : -1];
typedef char CameraControllerBase_off_lookLatched[offsetof(CameraControllerBase, lookLatched) == 0x10 ? 1 : -1];
typedef char CameraControllerBase_off_lookLatchTime[offsetof(CameraControllerBase, lookLatchTime) == 0x14 ? 1 : -1];
typedef char CameraControllerBase_off_lookLatchSum[offsetof(CameraControllerBase, lookLatchSum) == 0x18 ? 1 : -1];
typedef char CameraControllerBase_off_closeRadius[offsetof(CameraControllerBase, closeRadius) == 0x1C ? 1 : -1];
typedef char CameraControllerBase_off_closePitch[offsetof(CameraControllerBase, closePitch) == 0x20 ? 1 : -1];
typedef char CameraControllerBase_off_field24[offsetof(CameraControllerBase, field24) == 0x24 ? 1 : -1];
typedef char CameraControllerBase_off_resetPending[offsetof(CameraControllerBase, resetPending) == 0x25 ? 1 : -1];
typedef char CameraControllerBase_off_blocked[offsetof(CameraControllerBase, blocked) == 0x26 ? 1 : -1];
typedef char CameraControllerBase_off_unk27[offsetof(CameraControllerBase, unk27) == 0x27 ? 1 : -1];
typedef char CameraControllerBase_off_field_0x28[offsetof(CameraControllerBase, field_0x28) == 0x28 ? 1 : -1];
typedef char CameraControllerBase_off_targetHeight[offsetof(CameraControllerBase, targetHeight) == 0x2C ? 1 : -1];
typedef char CameraControllerBase_off_field30[offsetof(CameraControllerBase, field30) == 0x30 ? 1 : -1];
typedef char CameraControllerBase_off_followedObjects[offsetof(CameraControllerBase, followedObjects) == 0x34 ? 1 : -1];
typedef char CameraControllerBase_off_wheelNotches[offsetof(CameraControllerBase, wheelNotches) == 0x44 ? 1 : -1];
typedef char CameraControllerBase_off_zoomSetting[offsetof(CameraControllerBase, zoomSetting) == 0x48 ? 1 : -1];
typedef char CameraControllerBase_off_zoomStep[offsetof(CameraControllerBase, zoomStep) == 0x4C ? 1 : -1];
typedef char
    CameraControllerBase_off_scriptZoomTarget[offsetof(CameraControllerBase, scriptZoomTarget) == 0x50 ? 1 : -1];
typedef char CameraControllerBase_off_field54[offsetof(CameraControllerBase, field54) == 0x54 ? 1 : -1];
typedef char CameraControllerBase_off_targetChanged[offsetof(CameraControllerBase, targetChanged) == 0x58 ? 1 : -1];
typedef char CameraControllerBase_off_lastInputAnalog[offsetof(CameraControllerBase, lastInputAnalog) == 0x59 ? 1 : -1];
typedef char CameraControllerBase_off_unk5a[offsetof(CameraControllerBase, unk5a) == 0x5A ? 1 : -1];
typedef char CameraControllerBase_off_unk5b[offsetof(CameraControllerBase, unk5b) == 0x5B ? 1 : -1];
typedef char CameraControllerBase_off_pitchLock[offsetof(CameraControllerBase, pitchLock) == 0x5C ? 1 : -1];
typedef char CameraControllerBase_off_hadInput[offsetof(CameraControllerBase, hadInput) == 0x60 ? 1 : -1];
typedef char CameraControllerBase_off_unk61[offsetof(CameraControllerBase, unk61) == 0x61 ? 1 : -1];
typedef char CameraControllerBase_off_unk62[offsetof(CameraControllerBase, unk62) == 0x62 ? 1 : -1];
typedef char CameraControllerBase_off_unk63[offsetof(CameraControllerBase, unk63) == 0x63 ? 1 : -1];
typedef char CameraControllerBase_off_zoomLeast[offsetof(CameraControllerBase, zoomLeast) == 0x64 ? 1 : -1];
typedef char CameraControllerBase_off_zoomMost[offsetof(CameraControllerBase, zoomMost) == 0x68 ? 1 : -1];
typedef char CameraControllerBase_off_keyTurnRate[offsetof(CameraControllerBase, keyTurnRate) == 0x6C ? 1 : -1];
