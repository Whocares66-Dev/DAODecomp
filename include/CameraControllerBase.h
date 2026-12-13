#pragma once
// Drafted by tools/gen_headers.py for CameraControllerBase: verify and fix;
// every line is from what matched files prove.
#include "Core/ListQueue.h"
#include "ECBase/ECString.h"
#include <stddef.h>
typedef unsigned int ObjectId;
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
                                 CCObject *previous) = 0;                       // new slot 0, 0x008E17D6
    virtual void OnZoomChanged(float delta);                                    // new slot 1, 0x007EE680
    virtual bool IsTacticalCamera();                                            // new slot 2, 0x005C5E80
    virtual bool IsTacticalView();                                              // new slot 3, 0x005C5E80
    virtual ~CameraControllerBase();                                            // new slot 4, 0x007EEA50
    virtual void SyncZoomToScene();                                             // new slot 5, 0x007EE980
    virtual void vf18();                                                        // new slot 6, 0x005BDCF0
    virtual void Update(float dt);                                              // new slot 7, 0x007EEB70
    virtual void SnapToTarget();                                                // new slot 8, 0x005BDCF0
    virtual void ResetBehind();                                                 // new slot 9, 0x007EE9A0
    virtual void vf28(ObjectId actor, const Math::Vector4f *position);          // new slot 10, 0x00738C90
    virtual ECBase::ECString GetModeName() = 0;                                 // new slot 11, 0x008E17D6
    virtual Math::Vector4f *GetFocus(Math::Vector4f *__restrict out) const = 0; // new slot 12, 0x008E17D6
    virtual Math::Vector4f *GetPivotOffset(Math::Vector4f *out);                // new slot 13, 0x007EDC40
    virtual bool IsCameraAboveRoofCutoff();                                     // new slot 14, 0x005C5E80
    virtual bool vf3C();                                 // new slot 15, 0x005C5E80 (slot name unproven; exe
                                                         // target is the shared ReturnFalse)
    virtual bool vf40();                                 // new slot 16, Stub::ReturnTrue 0x004137C0
    virtual bool vf44();                                 // new slot 17, 0x005C5E80
    virtual bool IsPanDragging();                        // new slot 18, 0x005C5E80
    virtual void SendCameraTelemetry();                  // new slot 19, 0x005BDCF0
    void AddWheelZoomIn();                               // 0x007EDB60
    void AddWheelZoomOut();                              // 0x007EDB90
    void ApplyZoomDelta(float delta);                    // 0x007EDBD0
    CameraControllerBase(CameraRig *cameraRig);          // 0x007EE9B0
    void ClearWheelAccumulator();                        // 0x007EDBC0
    CCCreature *FindCreature(unsigned int id);           // 0x007EE810
    Math::Vector4f *GetCameraPlace(Math::Vector4f *out); // 0x007EE8F0
    float GetNormalizedZoom();                           // 0x007EE7D0
    Math::Vector4f *GetOrbitOffset(Math::Vector4f *out); // 0x007EDC10
    float GetZoomRange();                                // 0x007EE750
    float NormalizeZoom(float zoom);                     // 0x007EE770
    void ReadInput(float *yaw, float *pitch, float *zoom, float dt, unsigned int *horizontal, int *vertical,
                   char *directional);                          // 0x007EDC60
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
