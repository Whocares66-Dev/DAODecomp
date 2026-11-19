class GameModeController {
public:
    void SetRoofFade(bool on, float length, bool flag);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraControllerExplore {
public:
    virtual void OnTargetChanged(void* target, void* p2);
    virtual void OnZoomChanged();
    virtual bool IsTacticalCamera();
    virtual bool IsTacticalView();
    virtual ~CameraControllerExplore();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    virtual void SnapToTarget();
    virtual void ResetBehind();
    virtual void vf28();
    virtual void GetModeName();
    virtual void GetFocus();
    virtual void GetPivotOffset(float* out);
    virtual bool IsCameraAboveRoofCutoff();

    static float s_roofFadeSeconds;
    void UpdateRoofFade(bool immediate);
    char pad0[0x98];
    unsigned char roofFadeOn;
};

// FUNCTION: 0x0076F5A0
void CameraControllerExplore::UpdateRoofFade(bool immediate)
{
    float length = s_roofFadeSeconds;
    if (immediate) {
        length = 0.0f;
    }
    if (!roofFadeOn || immediate) {
        if (IsCameraAboveRoofCutoff()) {
            g_clientExoApp->gameModeController->SetRoofFade(true, length, immediate);
            roofFadeOn = 1;
            return;
        }
    }
    if (roofFadeOn || immediate) {
        if (!IsCameraAboveRoofCutoff()) {
            g_clientExoApp->gameModeController->SetRoofFade(false, length, immediate);
            roofFadeOn = 0;
        }
    }
}
