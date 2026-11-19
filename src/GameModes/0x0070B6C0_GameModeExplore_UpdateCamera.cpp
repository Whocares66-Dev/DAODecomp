// Candidate for 0x0070B6C0 GameModeExplore::UpdateCamera.

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

class Quaternion {
public:
    float x, y, z, w;
    static float Yaw(Quaternion* q);
};

class CameraRig {
public:
    char pad0[0x70];
    float finalPositionX;
    float finalPositionY;
    char pad1[0x18];
    Quaternion orientation;
    void Update(float dt);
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
    virtual void Update(float dt);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual Vec4* GetFocus(Vec4* out);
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

class AttributeFloat {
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
    virtual void SetValue(float v);
    char pad[0xc];
};

struct AttrStorage {
    char data[0x10];
};

// keeps its own GameModeExplore: C2227 left of '->Update' must point to class/struct/union/generic type
class GameModeExplore {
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
    virtual void UpdateCamera(float dt);
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void UpdateLookAtOffset();

    char pad0[0x54];
    CameraRig* cameraRig;

    static AttrStorage s_cameraPositionX;
    static AttrStorage s_cameraPositionY;
    static AttrStorage s_cameraOrientationY;
    static AttrStorage s_cameraPivotPositionX;
    static AttrStorage s_cameraPivotPositionY;
};

// FUNCTION: 0x0070B6C0
void GameModeExplore::UpdateCamera(float dt)
{
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    cam->Update(dt);
    if (cameraRig != 0) {
        cameraRig->Update(dt);
        UpdateLookAtOffset();
        ((AttributeFloat*)&s_cameraPositionX)->SetValue(cameraRig->finalPositionX);
        ((AttributeFloat*)&s_cameraPositionY)->SetValue(cameraRig->finalPositionY);
        CameraRig* rig = cameraRig;
        ((AttributeFloat*)&s_cameraOrientationY)->SetValue(Quaternion::Yaw(&rig->orientation));
        Vec4 focus;
        cam = g_clientExoApp->gameModeController->cameraController;
        Vec4* f1 = cam->GetFocus(&focus);
        ((AttributeFloat*)&s_cameraPivotPositionX)->SetValue(f1->x);
        cam = g_clientExoApp->gameModeController->cameraController;
        Vec4* f2 = cam->GetFocus(&focus);
        ((AttributeFloat*)&s_cameraPivotPositionY)->SetValue(f2->y);
    }
}
