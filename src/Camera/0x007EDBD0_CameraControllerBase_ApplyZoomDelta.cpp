class CameraControllerBase {
public:
    virtual void vf0();
    virtual void OnZoomChanged(float zoom);

    int pad0[8];
    short unk24;
    unsigned char blocked;
    unsigned char unk27;
    int pad1[8];
    float zoomSetting;
    float zoomStep;

    void ApplyZoomDelta(float delta);
};

// FUNCTION: 0x007EDBD0
void CameraControllerBase::ApplyZoomDelta(float delta) {
    if (delta == 0.0f && blocked == 0) {
        return;
    }
    float step = delta * zoomStep;
    zoomSetting = zoomSetting + step;
    OnZoomChanged(step);
}
