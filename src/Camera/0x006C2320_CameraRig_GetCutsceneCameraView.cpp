// Candidate for 0x006C2320 CameraRig::GetCutsceneCameraView. Check: python tools/daocheck.py <this file>

class CutscenePlayer {
public:
    char pad0[0x94];
    int state;
    void GetCameraView(void* outPosition, void* outOrientation, float* outFov);
};

class CameraRig {
public:
    char pad0[0x110];
    CutscenePlayer* cutscenePlayer;
    bool GetCutsceneCameraView(void* outPosition, void* outOrientation, float* outFov);
};

// FUNCTION: 0x006C2320
bool CameraRig::GetCutsceneCameraView(void* outPosition, void* outOrientation, float* outFov)
{
    if (cutscenePlayer->state == 3) {
        cutscenePlayer->GetCameraView(outPosition, outOrientation, outFov);
        return true;
    }
    return false;
}
