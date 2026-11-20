class CameraControllerBase {
public:
    void OnZoomChanged(float zoom);
    char pad0[0x26];
    unsigned char blocked;
    char pad1[0x48 - 0x27];
    float zoomSetting;
};
class CameraControllerExplore : public CameraControllerBase {
public:
    bool IsTacticalViewClear(bool wide);
    void OnZoomChanged(float zoom);
    char pad2[0x90 - 0x4C];
    int tacticalViewFlag;
    char pad3[0x9E - 0x94];
    unsigned char tacticalBlocked;
    static float s_closeViewZoom;
};
// FUNCTION: 0x0076FAA0
void CameraControllerExplore::OnZoomChanged(float zoom)
{
    if (tacticalViewFlag == 1) {
        if (blocked != 0) {
            float value = s_closeViewZoom > zoomSetting ? s_closeViewZoom : zoomSetting;
            tacticalBlocked = 1;
            zoomSetting = value;
        }
    } else {
        if (zoom < 0.0f && !IsTacticalViewClear(false)) {
            float value = zoomSetting > s_closeViewZoom ? zoomSetting : s_closeViewZoom;
            zoomSetting = value;
        }
        if (zoom > 0.0f) tacticalBlocked = 0;
    }
    CameraControllerBase::OnZoomChanged(zoom);
}
