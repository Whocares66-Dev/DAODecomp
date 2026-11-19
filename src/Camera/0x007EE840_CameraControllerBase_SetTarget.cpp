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

    int rig;
    unsigned int targetId;
    char pad0[0x58 - 0x0C];
    unsigned char targetChanged;
};

// FUNCTION: 0x007EE840
void CameraControllerBase::SetTarget(unsigned int id) {
    if (id != targetId) {
        void* a = FindCreature(id);
        void* b = FindCreature(targetId);
        if (a != 0 && b != 0) {
            targetChanged = 1;
        }
        targetId = id;
        OnTargetChanged(a, b);
    }
}
