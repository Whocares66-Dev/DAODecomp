// Candidate for 0x007EE980 CameraControllerBase::SyncZoomToScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    void SetZoom(float zoom);
};

class CameraControllerBase {
public:
    int unk0;
    CameraRig* unk4;
    float GetNormalizedZoom();
    void SyncZoomToScene();
};

// FUNCTION: 0x007EE980
void CameraControllerBase::SyncZoomToScene() {
    unk4->SetZoom(GetNormalizedZoom());
}
