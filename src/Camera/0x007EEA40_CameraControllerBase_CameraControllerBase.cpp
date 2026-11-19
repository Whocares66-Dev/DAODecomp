// Candidate for 0x007EEA40 CameraControllerBase::~CameraControllerBase. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct list {
    ~list();
};
}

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
    virtual bool vf3C();
    virtual void vf40();
    virtual bool vf44();
    virtual bool IsPanDragging();
    virtual void SendCameraTelemetry();

    int pad0[12];
    std::list<unsigned int> followedObjects;
};

// FUNCTION: 0x007EEA40
CameraControllerBase::~CameraControllerBase() {
}

