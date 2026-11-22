#include "../../include/DebugWorldSpaceTextFloaty.h"
#include "Eclipse/IGraphics.h"  // verified class header (tools/adopt.py)
// The scene header also carries legacy declarations of these unrelated types.
// Keep those separate from the floaty's string and the camera's own interface.
#define wstring SceneWstring
#define ICamera SceneCamera
#define Vector4f SceneVector4f
#include "Graphics/ISceneInstance.h"
#undef Vector4f
#undef ICamera
#undef wstring
// ICamera.h leaves the output parameter off slot 14 (see Renderer/ICameraInternal.h).
#define Slot14() Slot14(float* position)
#include "Graphics/ICamera.h"
#undef Slot14

extern Eclipse::IGraphics* g_graphics;

struct GFxValue {
    GFxValue() : type(0) {}
    int type;
    int unk4;
    union {
        double number;
        const wchar_t* wideString;
    } value;
};

class GuiMovie {
public:
    void Invoke(const char* method, GFxValue* result, GFxValue* args, int count);
};

namespace GUI {
class ScaleformManager {
public:
    GuiMovie* FindMovie(const std::wstring& name);
};
class GUIFloatyLayer {
public:
    void WorldToStage(const float* worldPos, float* x, float* y, bool* onScreen);
};
}
extern GUI::ScaleformManager* g_scaleformManager;
extern std::wstring g_floatyLayerMovieName;

class FloatyLayer {
public:
    static FloatyLayer* Get();
};

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    static float Distance(void* a, void* b);
};
}

// FUNCTION: 0x00764670
DebugWorldSpaceTextFloaty::DebugWorldSpaceTextFloaty()
{
}

// FUNCTION: 0x007646E0
bool DebugWorldSpaceTextFloaty::IsKind(int kind)
{
    return kind == 6;
}

class __declspec(novtable) DebugWorldSpaceTextFloaty;

// FUNCTION: 0x007646F0
DebugWorldSpaceTextFloaty::~DebugWorldSpaceTextFloaty()
{
}

// FUNCTION: 0x00764C60
void DebugWorldSpaceTextFloaty::Init(bool show, int target, int extra)
{
    Floaty::Init(show, (void*)target, extra);
    if (show) {
        Floaty::QueueCreate(5);
    }
}

// FUNCTION: 0x00764C90
void DebugWorldSpaceTextFloaty::Update(float dt)
{
    float x = 0.0f;
    float y = 0.0f;
    bool onScreen = false;
    Graphics::ICamera* camera = static_cast<Graphics::ICamera*>(static_cast<Graphics::ISceneInstance*>(g_graphics->GetCurrentScene())->GetCamera());
    if (camera != 0) {
        ((GUI::GUIFloatyLayer*)FloatyLayer::Get())->WorldToStage(
            (const float*)&data, &x, &y, &onScreen);
        if (onScreen)
            Show();
        else
            Hide();

        if (unk18 != 0) {
            GuiMovie* movie;
            {
                float distance;
                Math::Vector4f position;
                position.x = 0.0f;
                position.y = 0.0f;
                position.z = 0.0f;
                // Slot 14 is the position query on the world camera interface.
                camera->Slot14(&position.x);
                distance = Math::Vector4f::Distance(&data, &position);
                movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
                if (movie != 0) {
                    {
                        GFxValue result;
                        GFxValue args[4];
                        args[0].type = 3;
                        double id = (double)unk14;
                        args[0].value.number = id;
                        args[1].type = 3;
                        args[1].value.number = (double)x;
                        args[2].type = 3;
                        args[2].value.number = (double)y;
                        args[3].type = 3;
                        args[3].value.number = (double)distance;
                        movie->Invoke("FloatyLayer.SetFloatyPosition", &result, args, 4);
                    }
                }
            }

            if (movie != 0) {
                GFxValue args[2];
                args[0].type = 3;
                double id = (double)unk14;
                args[0].value.number = id;
                const wchar_t* label = text.c_str();
                args[1].type = 5;
                args[1].value.wideString = label;
                movie->Invoke("FloatyLayer.UpdateDebugWorldSpaceTextFloatyData", 0, args, 2);
            }
        }
    }
}

