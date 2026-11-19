// Candidate for 0x007EE7D0 CameraControllerBase::GetNormalizedZoom. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    char pad0[0x48];
    float zoomSetting;
    float NormalizeZoom(float zoom);
    float GetNormalizedZoom();
};

// FUNCTION: 0x007EE7D0
float CameraControllerBase::GetNormalizedZoom() {
    return NormalizeZoom(zoomSetting);
}
