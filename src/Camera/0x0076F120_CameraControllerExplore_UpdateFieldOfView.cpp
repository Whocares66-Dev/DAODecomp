class CameraRig {
public:
    void SetFOV(float fov, float seconds, int easeKind);
};

class CameraControllerBase {
public:
    float Zoom();
    int unk0;
    CameraRig* rig;
};

class CameraControllerExplore : public CameraControllerBase {
public:
    float GetViewBlend(bool towardTactical);
    static float s_closeViewZoom;
    static float s_closeFieldOfView;
    static float s_tacticalFieldOfView;
    void UpdateFieldOfView();
};

// FUNCTION: 0x0076F120
void CameraControllerExplore::UpdateFieldOfView()
{
    float zoom = Zoom();
    if (zoom >= s_closeViewZoom) {
        rig->SetFOV(s_closeFieldOfView, 0.0f, 0);
        return;
    }
    float blend = GetViewBlend(true);
    rig->SetFOV((1.0f - blend) * s_closeFieldOfView + s_tacticalFieldOfView * blend, 0.0f, 0);
}
