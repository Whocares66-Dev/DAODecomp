// Candidate for 0x007EE9B0 CameraControllerBase::CameraControllerBase. Check: python tools/daocheck.py <this file>

namespace Core {
template <class T>
struct ListQueue {
    ListQueue(int alloc);
    int pad[4];
};
}

class CameraRig;

class CameraControllerBase {
public:
    CameraControllerBase(CameraRig* rig);
    virtual void OnTargetChanged() = 0;
    virtual void OnZoomChanged();
    virtual bool IsTacticalCamera();
    virtual void IsTacticalView();
    virtual ~CameraControllerBase();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    virtual void SnapToTarget();
    virtual void ResetBehind();
    virtual void vf28();
    virtual void GetModeName() = 0;
    virtual void GetFocus() = 0;
    virtual void GetPivotOffset();
    virtual bool IsCameraAboveRoofCutoff();
    virtual bool vf3C();
    virtual void vf40();
    virtual bool vf44();
    virtual bool IsPanDragging();
    virtual void SendCameraTelemetry();

    CameraRig* rig;                 // +0x04
    unsigned int targetId;          // +0x08
    float farRadius;                // +0x0C
    int lookLatched;                // +0x10
    float lookLatchTime;            // +0x14
    int lookLatchSum;               // +0x18
    float closeRadius;              // +0x1C
    float closePitch;               // +0x20
    unsigned char field24;          // +0x24
    unsigned char resetPending;     // +0x25
    unsigned char blocked;          // +0x26
    unsigned char pad27;            // +0x27
    float field28;                  // +0x28
    float targetHeight;             // +0x2C
    float field30;                  // +0x30
    Core::ListQueue<unsigned int> followedObjects;  // +0x34
    int wheelNotches;               // +0x44
    float zoomSetting;              // +0x48
    float zoomStep;                 // +0x4C
    float scriptZoomTarget;         // +0x50
    float field54;                  // +0x54
    unsigned char targetChanged;    // +0x58
    unsigned char lastInputAnalog;  // +0x59
    int pitchLock;                  // +0x5C
    unsigned char hadInput;         // +0x60
    float zoomLeast;                // +0x64
    float zoomMost;                 // +0x68
    float keyTurnRate;              // +0x6C

    static const float s_noTargetHeight;
};

const float CameraControllerBase::s_noTargetHeight = -9999.0f;

// FUNCTION: 0x007EE9B0
CameraControllerBase::CameraControllerBase(CameraRig* param_1)
    : farRadius(0.0f), lookLatchTime(0.0f), closeRadius(1.0f), rig(param_1),
      targetId(0xffffffff), field28(0.0f), lookLatched(0), targetHeight(0.0f),
      lookLatchSum(0), field30(0.0f), field24(0), resetPending(0), blocked(0),
      followedObjects(0)
{
    zoomSetting = 0.0f;
    wheelNotches = 0;
    targetChanged = 0;
    zoomStep = 0.4f;
    hadInput = 0;
    {
        float& dst = scriptZoomTarget;
        pitchLock = 1;
        dst = s_noTargetHeight;
    }
    field54 = 0.0f;
    zoomLeast = -1.0f;
    zoomMost = 1.0f;
    keyTurnRate = 0.0f;
}

