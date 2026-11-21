#include <xmmintrin.h>

struct Quat4 {
    float x, y, z, w;
};

__declspec(align(16)) struct Vec4a {
    float x, y, z, w;
};

__declspec(align(16)) struct ListenerFrame {
    Quat4 orient;
    Vec4a vel;
    Vec4a pos;
};

class SoundManager {
public:
    static SoundManager* Get();
    bool SetListenerPosition(float* camera, float* player);
    bool FlushListenerPosition();
    void SetListenerOrientationFromQuat(float* quat);
};

class GameMode {
public:
    char pad0[0x58];
    void* cameraRig;
    int unk5C;
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;

    void* GetCamera();
    int GetControlledCreatureId();
    static void* __stdcall GetCreatureById(int id);
    void* GetControlledCreature();
    void UpdateSoundListener();
};

// Body of CClientExoApp::GetCamera (0x005D5000), a callee defined earlier in this file.
void* CClientExoApp::GetCamera()
{
    GameModeController* gmc = gameModeController;
    if (gmc != 0) {
        GameMode* mode = gmc->currentModeObject;
        if (mode != 0) {
            return mode->cameraRig;
        }
    }
    return 0;
}

// Body of CClientExoApp::GetControlledCreature (0x005D5CC0), a callee defined earlier in this file.
void* CClientExoApp::GetControlledCreature()
{
    return GetCreatureById(GetControlledCreatureId());
}

// FUNCTION: 0x005D6610
void CClientExoApp::UpdateSoundListener()
{
    ListenerFrame f;
    f.pos.x = 0.0f;
    f.pos.y = 0.0f;
    f.pos.z = 0.0f;

    int mode = gameModeController->GetGameMode();
    float* p1;
    float* p2;
    if (mode == 9 || mode == 8 || mode == -1) {
        SoundManager::Get()->SetListenerPosition(&f.pos.x, 0);
        goto flush;
    } else {
        if (mode == 5 || mode == 4) {
            goto flush;
        }

        f.vel.x = 0.0f;
        f.vel.y = 0.0f;
        f.vel.z = 0.0f;
        f.orient.x = 0.0f;
        f.orient.y = 0.0f;
        f.orient.z = 0.0f;
        f.orient.w = 1.0f;
        bool moved = false;

        void* cam = GetCamera();
        if (cam != 0) {
            *(__m128*)&f.pos = *(__m128*)((char*)cam + 0x70);
            if (mode != 6 && mode != 12) {
                void* creature = GetControlledCreature();
                if (creature != 0) {
                    *(__m128*)&f.vel = *(__m128*)((char*)creature + 0x120);
                    f.vel.z = f.vel.z + 1.7999999523162842;
                    moved = true;
                }
            }
            f.orient.x = *(float*)((char*)cam + 0x90);
            f.orient.y = *(float*)((char*)cam + 0x94);
            f.orient.z = *(float*)((char*)cam + 0x98);
            f.orient.w = *(float*)((char*)cam + 0x9c);
            SoundManager::Get()->SetListenerOrientationFromQuat(&f.orient.x);
        }
        SoundManager::Get()->SetListenerPosition(&f.pos.x, moved ? &f.vel.x : 0);
    }
flush:
    SoundManager::Get()->FlushListenerPosition();
}


