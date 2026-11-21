#include <xmmintrin.h>

__declspec(align(16)) struct Vec4Aligned {
    float x;
    float y;
    float z;
    float w;
};

class CameraRig {
public:
    char pad0[0x40];
    int orbitBlendMode;
    float yawRate;
    float pitchRate;
    bool SetPositionTarget(const void* position);
    void SetZoom(float value);
    bool IsPositionBlending();
};

class CameraControllerBase {
public:
    virtual void OnTargetChanged(void* a, void* b) = 0;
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

    void* FindCreature(unsigned int id);
    void SetTarget(unsigned int id);
    void UpdateTargetHeight(float dt);
    __declspec(noalias) void ReadInput(float* a, float* b, float* c, float dt, unsigned int* d, int* e, char* f);
    float GetNormalizedZoom();
    void* GetCameraPlace(Vec4Aligned* out);
    void ApplyZoomDelta(float delta);
    void ClearWheelAccumulator();

    CameraRig* rig;
    unsigned int targetId;
    int unk0c[6];
    unsigned char unk24;
    unsigned char resetPending;
    unsigned char blocked;
    unsigned char unk27;
    float unk28;
    float targetHeight;
    int unk30;
    int followed[4];
    int wheelNotches;
    float zoomSetting;
    float zoomStep;
    float scriptZoomTarget;
    int unk54;
    unsigned char targetChanged;
    unsigned char lastInputAnalog;
    unsigned char unk5a;
    unsigned char unk5b;
    int pitchLock;
    unsigned char hadInput;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    float zoomLeast;
    float zoomMost;
    float keyTurnRate;
};

// FUNCTION: 0x007EEB70
void CameraControllerBase::Update(float dt) {
    CameraControllerBase* self = this;
    if (resetPending != 0) {
        ResetBehind();
        resetPending = 0;
    }
    UpdateTargetHeight(dt);
    Vec4Aligned place;
    struct { float pitch, yaw, zoomIn; } input;
    ReadInput(&input.yaw, &input.pitch, &input.zoomIn, dt, 0, 0, 0);
    int hasInput = (input.yaw == 0.0f && input.pitch == 0.0f && input.zoomIn == 0.0f) ? 0 : 1;
    self->hadInput = hasInput;

    int pl = self->pitchLock;
    if (self->pitchLock == 1) {
        input.pitch = 0.0f;
    }
    self->rig->orbitBlendMode = pl;
    CameraRig* ratesRig = self->rig;
    ratesRig->yawRate = -input.yaw;
    ratesRig->pitchRate = -input.pitch;
    if (self->scriptZoomTarget != -9999.0f) {
      if (dt != 65505.0) {
        if (self->scriptZoomTarget > self->zoomSetting) {
            input.zoomIn = dt + self->zoomSetting;
            self->zoomSetting = input.zoomIn;
            if (self->zoomMost < input.zoomIn) { self->zoomSetting = self->zoomMost; self->scriptZoomTarget = -9999.0f; }
        } else {
            input.zoomIn = self->zoomSetting - dt;
            self->zoomSetting = input.zoomIn;
            if (input.zoomIn < self->zoomLeast) { self->zoomSetting = self->zoomLeast; self->scriptZoomTarget = -9999.0f; }
        }
      }
    } else {
      ApplyZoomDelta(input.zoomIn);
    }
    self->rig->SetZoom(GetNormalizedZoom());
    if (self->rig->IsPositionBlending()) {
        CameraRig* r = self->rig;
        void* p = GetCameraPlace(&place);
        r->SetPositionTarget(p);
    }
    ClearWheelAccumulator();
}
