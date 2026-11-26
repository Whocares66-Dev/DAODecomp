#include "CameraRig.h"

class CutscenePlayer {
public:
    char pad0[0x94];
    int state;
    void GetCameraView(void* outPosition, void* outOrientation, float* outFov);
};

class World {
public:
    class __declspec(align(16)) HitResult {
    public:
        float unk0;
        float unk4;
        float unk8;
        int unkC;
        int unk10;
        int unk14;
        char unk18;
        int unk1C;
        int unk20[4];
        HitResult();
    };
    bool OverlapSphereNearest(World::HitResult* outPos, void* centre, float radius, unsigned int mask);
};

class ClientExoApp {
public:
    char pad0[0x10C];
    World* world;
};

extern ClientExoApp* g_clientExoApp;

class CameraBehaviour {
public:
    char pad0[0x38];
    float pullInReleaseSpeed;
};

// From src/Camera/0x006C2320_CameraRig_GetCutsceneCameraView.cpp
// FUNCTION: 0x006C2320
bool CameraRig::GetCutsceneCameraView(void* outPosition, void* outOrientation, float* outFov)
{
    if (cutscenePlayer->state == 3) {
        cutscenePlayer->GetCameraView(outPosition, outOrientation, outFov);
        return true;
    }
    return false;
}

// From src/Camera/0x006C28B0_CameraRig_IsSphereClear.cpp
// FUNCTION: 0x006C28B0
bool CameraRig::IsSphereClear(void* position, bool wide)
{
    static float s_wideRadiusScale = 10.0f;
    bool result = false;
    World* world = g_clientExoApp->world;
    if (world != 0) {
        float radius = 0.25f;
        if (wide) {
            radius = s_wideRadiusScale * 0.25;
        }
        World::HitResult hit;
        result = world->OverlapSphereNearest(&hit, position, radius, 0x1024);
    }
    return result == false;
}

// From src/Camera/0x006C2BC0_CameraRig_SetPitch.cpp
// FUNCTION: 0x006C2BC0
void CameraRig::SetPitch(float pitch)
{
    CameraBehaviour* b = (CameraBehaviour *)(FindBehaviour(2, 0));
    if (b != 0) {
        b->pullInReleaseSpeed = pitch;
    }
    measuredPitch = pitch;
    pitchKept = pitch;
}
