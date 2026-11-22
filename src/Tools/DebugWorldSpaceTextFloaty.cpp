#include "../../include/DebugWorldSpaceTextFloaty.h"

namespace Graphics {
class ICamera {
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
    virtual void vf30();
    virtual void vf34();
    virtual void* GetPosition(void* out);
};
class ISceneInstance {
public:
    ICamera* GetCamera(); // Folded getter at 0x0086E0F0, member +0xC0.
};
}
namespace Eclipse {
class IGraphics {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect();
    virtual void RemoveFrameBufferEffect();
    virtual void SetCurrentScene();
    virtual Graphics::ISceneInstance* GetCurrentScene();
};
}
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
    Graphics::ICamera* camera = g_graphics->GetCurrentScene()->GetCamera();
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
                camera->GetPosition(&position);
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

