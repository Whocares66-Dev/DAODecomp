#include <windows.h>
// Add the wide-string constructor overload used by this function.
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


class GameMode {
public:
    virtual void Leave(int arg);
    int pad0[0x5c / 4];
    int modeNumber;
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
        DeactivateInputMode(0, L"GameModeFlyCam");
    }
    Stub* s = (Stub*)g_graphics->vf24();
    Camera* cam = s->GetDword_0xC0();
    cam->SetClip(DAT_00aff3e8, g_cameraFarClipDistance);
    GameMode::Leave(arg);
}
