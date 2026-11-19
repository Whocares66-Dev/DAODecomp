class CameraTargetBase {
public:
    int pad0[9];
    float unk24;
};

class CameraControllerBase {
public:
    int unk0;
    CameraTargetBase* target;
    int pad8[23];
    float zoomLeast;
    float zoomMost;
    float Zoom();
};

// FUNCTION: 0x007EE7E0
float CameraControllerBase::Zoom() {
    float t = target->unk24;
    return (1.0f - t) * zoomLeast + zoomMost * t;
}
