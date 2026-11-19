class CameraRig {
public:
    bool StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY, float seconds);
};

class CClientExoApp {
public:
    void* GetCamera();
};

extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static void __stdcall StartCameraShake(int durationMs, float a, float b, float c, float d);
};

// FUNCTION: 0x0079D4D0
void __stdcall VfxManager::StartCameraShake(int durationMs, float a, float b, float c, float d)
{
    CameraRig* camera = (CameraRig*)g_clientExoApp->GetCamera();
    if (camera != 0) {
        camera->StartShake(a, b, c, d, (float)((double)durationMs / 1000.0));
    }
}
