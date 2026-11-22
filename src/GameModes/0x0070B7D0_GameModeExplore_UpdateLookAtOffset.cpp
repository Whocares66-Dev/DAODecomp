// Candidate for 0x0070B7D0 GameModeExplore::UpdateLookAtOffset. Check: python tools/daocheck.py <this file>
#include <math.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

// Angle operations absent from the shared Vector3 declaration.
namespace VectorAngle {
struct Vector3 {
    static float __cdecl Elevation(const ::Vector3* v);
    static float __cdecl ToAngle(const ::Vector3& v);
};
}

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class CameraRig {
public:
    char pad0[0x90];
    Quaternion orientation;
};

class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
};

class CCCreature {
public:
    char pad0[0x130];
    float f130;
    float f134;
    float f138;
    void SetLookAtOffset(float yaw, float pitch);
};

class CameraControllerExplore {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool IsCameraAboveRoofCutoff();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

CCCreature* GetControlledCreature();

class GameMode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    char pad0[0x54];
    CameraRig* cameraRig;
};

class GameModeExplore : public GameMode {
public:
    virtual void UpdateLookAtOffset();
};

// FUNCTION: 0x0070B7D0
void GameModeExplore::UpdateLookAtOffset()
{
    CCCreature* creature = GetControlledCreature();
    if (creature != 0) {
        float a,b; a = 0.0f;
        b = 0.0f;
        Input* input = Input::Get();
        if (!input->IsDown(0x19) && this->cameraRig != 0) {
            __declspec(align(16)) Vector3 v;
            v.x = creature->f130;
            v.y = creature->f134;
            v.z = creature->f138;
            float pitch = Quaternion::Pitch(&this->cameraRig->orientation);
            a = Angle::Wrap(pitch - VectorAngle::Vector3::Elevation(&v), -180.0f, 180.0f);
            CameraRig* rig = this->cameraRig;
            float yaw = Quaternion::Yaw(&rig->orientation);
            b = Angle::Wrap(yaw - VectorAngle::Vector3::ToAngle(v), -180.0f, 180.0f);
            float absB = fabsf(b);
            if (120.0 < absB) {
                a = 0.0f;
                b = 0.0f;
            }
        }
        CameraControllerExplore* cc = g_clientExoApp->gameModeController->cameraController;
        if (cc->IsCameraAboveRoofCutoff()) {
            a = 0.0f;
        }
        creature->SetLookAtOffset(b, a);
    }
}


