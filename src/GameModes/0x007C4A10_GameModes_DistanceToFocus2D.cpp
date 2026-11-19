// Candidate for 0x007C4A10 GameModes::DistanceToFocus2D.

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    static float __cdecl Distance2D(const Vector4f* a, const Vector4f* b);
};
}

class CameraControllerExplore {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual Math::Vector4f* GetFocus(Math::Vector4f* out);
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

class GameModes {
public:
    // FUNCTION: 0x007C4A10
    static float __cdecl DistanceToFocus2D(void* position);
};

float __cdecl GameModes::DistanceToFocus2D(void* position)
{
    float result = 0.0f;
    if (g_clientExoApp != 0) {
        GameModeController* gm = g_clientExoApp->gameModeController;
        if (gm != 0) {
            CameraControllerExplore* cam = gm->cameraController;
            if (cam != 0) {
                Math::Vector4f focus;
                result = Math::Vector4f::Distance2D((const Math::Vector4f*)position, cam->GetFocus(&focus));
            }
        }
    }
    return result;
}
