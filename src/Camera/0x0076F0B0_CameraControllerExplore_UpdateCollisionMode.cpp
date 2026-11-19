class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

class CameraControllerBase {
public:
    float Zoom();
};

class CameraControllerExplore : public CameraControllerBase {
public:
    void UpdateCollisionMode();
    int unk0;
    CameraRig* rig;
    char pad0[0x64 - 8];
    float zoomLeast;
    char pad1[0x9d - 0x68];
    unsigned char roomLevel;
    static float s_closeViewZoom;
};

// FUNCTION: 0x0076F0B0
void CameraControllerExplore::UpdateCollisionMode()
{
    float zoom = Zoom();
    CameraRig* r = rig;
    if (zoom == zoomLeast) {
        if (roomLevel != 0) {
            r->SetCollisionMode(0, false);
            return;
        }
        r->SetCollisionMode(3, false);
        return;
    }
    if (zoom < s_closeViewZoom) {
        r->SetCollisionMode(2, false);
        return;
    }
    r->SetCollisionMode(1, false);
}
