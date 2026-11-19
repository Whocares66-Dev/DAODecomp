// Candidate for 0x0076EF00 CameraControllerExplore::~CameraControllerExplore. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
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
    virtual bool IsTacticalCamera2();
    virtual void vf40();
    virtual bool IsTacticalCamera3();
    virtual bool IsPanDragging();
    virtual void SendCameraTelemetry();
};

class CameraControllerExplore : public CameraControllerBase {
public:
    virtual void OnTargetChanged();
    virtual void OnZoomChanged();
    virtual bool IsTacticalCamera();
    virtual void IsTacticalView();
    virtual ~CameraControllerExplore();
    virtual void SyncZoomToScene();
    virtual void Update(float dt);
    virtual void SnapToTarget();
    virtual void ResetBehind();
    virtual void GetModeName();
    virtual void GetFocus();
    virtual void GetPivotOffset();
    virtual bool IsCameraAboveRoofCutoff();
    virtual bool IsPanDragging();
    virtual void SendCameraTelemetry();
};

// FUNCTION: 0x0076EF00
CameraControllerExplore::~CameraControllerExplore() {}
