class CameraRig {
public:
    int pad0[8];
    float measuredPitch;
};

class CameraControllerBase {
public:
    float Zoom();
};

class CameraControllerExplore {
public:
    int pad0;
    CameraRig* rig;
    char pad1[0x40];
    float zoomSetting;
    char pad2[0x64 - 0x4C];
    float zoomLeast;
    char pad3[0x90 - 0x68];
    int tacticalViewFlag;
    char pad4[0x98 - 0x94];
    float keptPitchDegrees;
    static float s_closeViewZoom;
    void SetPitchLockForView();
    static void __stdcall UpdatePitch(float dt);
    void UpdateFieldOfView();
    void UpdateViewSwitch(float dt);
};

// FUNCTION: 0x0076FBF0
void CameraControllerExplore::UpdateViewSwitch(float dt)
{
    float fVar1;
    float fVar2 = ((CameraControllerBase*)this)->Zoom();
    if (!(fVar2 < s_closeViewZoom) || !(zoomSetting < s_closeViewZoom) || tacticalViewFlag == 1) {
        if (!(!(fVar2 < s_closeViewZoom) || !(zoomSetting > zoomLeast) || tacticalViewFlag == 0)) {
            if (s_closeViewZoom < zoomSetting) {
                fVar1 = zoomSetting;
            } else {
                fVar1 = s_closeViewZoom;
            }
            zoomSetting = fVar1;
        }
    } else {
        if (keptPitchDegrees == 65505.0) {
            keptPitchDegrees = rig->measuredPitch * 57.29582595825195;
        }
        zoomSetting = zoomLeast;
    }
    if (s_closeViewZoom <= fVar2) {
        tacticalViewFlag = 0;
    } else {
        tacticalViewFlag = 1;
    }
    SetPitchLockForView();
    UpdatePitch(dt);
    UpdateFieldOfView();
}
