#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class GameMode {
public:
    virtual void Leave(int arg);
    int pad0[0x5c / 4];
    int modeNumber;
};

class InputModes {
public:
    static InputModes* Get();
    void Deactivate(int* slot, std::wstring* name);
};

class Camera {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void SetClip(float nearPlane, float farPlane);
};

class GraphicsDevice {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void* vf24();
};

class Stub {
public:
    Camera* GetDword_0xC0();
};

extern GraphicsDevice* g_graphics;
extern float g_cameraFarClipDistance;
extern float DAT_00aff3e8;

class GameModeFlyCam : public GameMode {
public:
    virtual void Leave(int arg);
};

// FUNCTION: 0x0076D560
void GameModeFlyCam::Leave(int arg)
{
    {
        std::wstring name(L"GameModeFlyCam");
        int slot = 0;
        InputModes::Get()->Deactivate(&slot, &name);
    }
    Stub* s = (Stub*)g_graphics->vf24();
    Camera* cam = s->GetDword_0xC0();
    cam->SetClip(DAT_00aff3e8, g_cameraFarClipDistance);
    GameMode::Leave(arg);
}
