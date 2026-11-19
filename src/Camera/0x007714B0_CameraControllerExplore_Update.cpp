class Stub {
public:
    float GetFloat_0xC();
};

class ClientOptions {
public:
    int pad0[0x370 / 4];
    Stub stub;
};

extern ClientOptions* g_ClientOptions;

class CameraControllerBase {
public:
    void Update(float dt);
};

class CameraControllerExplore : public CameraControllerBase {
public:
    static float s_wheelStepScale;
    static float g_closeDistance;
    static float g_farDistance;

    void UpdateViewSwitch(float dt);
    void UpdateFocus(float dt);
    void ApplyOrbit();
    void UpdateRoofFade(bool immediate);
    void UpdateCollisionMode();
    void ReleaseBlockedTactical();
    void UpdateUsageStats(float dt);

    void Update(float dt);

    int pad0[3];
    float farRadius;        // +0x0C
    int pad1[3];
    float closeRadius;      // +0x1C
    int pad2[(0x4C - 0x20) / 4];
    float zoomStep;         // +0x4C
};

// FUNCTION: 0x007714B0
void CameraControllerExplore::Update(float dt)
{
    zoomStep = g_ClientOptions->stub.GetFloat_0xC() * s_wheelStepScale;
    closeRadius = g_closeDistance;
    farRadius = g_farDistance;
    UpdateViewSwitch(dt);
    CameraControllerBase::Update(dt);
    UpdateFocus(dt);
    ApplyOrbit();
    UpdateRoofFade(false);
    UpdateCollisionMode();
    ReleaseBlockedTactical();
    UpdateUsageStats(dt);
}
