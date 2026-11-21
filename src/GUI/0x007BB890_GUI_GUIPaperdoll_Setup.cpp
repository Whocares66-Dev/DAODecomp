#include <xmmintrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    void* pad0;
    T* first;
    T* last;
    T* end;
    unsigned size() const {
        if (!first) return 0;
        return static_cast<unsigned>(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }

};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
    bool operator==(const wchar_t* text);
};
template<class T> class ECDynArray : public std::vector<void*> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < size()) {
            return reinterpret_cast<T&>(std::vector<void*>::operator[](i));
        }
        return s_default;
    }
};
}

struct Color {
    float x, y, z, w;
    Color(float red, float green, float blue, float alpha)
        : x(red), y(green), z(blue), w(alpha) {}
};
namespace Graphics { class GraphicsDriver; class ISceneInstance; class IBaseObject; }
namespace GraphicsStructures { class SceneCamera; }
namespace Multithreading { template<class T> struct SynchSafePointer { int handle; int count; }; }
namespace Renderer {
class Renderer {
public:
    static Renderer* CreateForTexture(Graphics::GraphicsDriver* device, const Multithreading::SynchSafePointer<void>& smartPtr);
    void SetClearColor(const Color& rgba);
    int pad[31];
    bool unk7C;
    __forceinline void SetFlag7C(bool enabled) { unk7C = enabled; }
};
}

namespace Graphics {
GraphicsDriver* __cdecl GetDirectDriver();
class ISceneInstance {
public:
    void AddObject(IBaseObject* obj, int flags);
    void SetCamera(GraphicsStructures::SceneCamera* camera, bool ownsCamera, bool setOwnership);
    int pad[33];
    Renderer::Renderer* unk84;
    __forceinline void SetRenderer(Renderer::Renderer* renderer) { unk84 = renderer; }
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    SceneCamera(const std::wstring& name, bool applyAspectCorrection, int orthogonal);
    int pad[16];
};
}

struct Quaternion {
    float x, y, z, w;
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    __forceinline Quaternion& operator=(const Quaternion& r) {
        x = r.x;
        y = r.y;
        z = r.z;
        w = r.w;
        return *this;
    }
};

class CCWayPoint {
public:
    char pad0[0xb8];
    ECBase::ECString tag;
    char padD4[0x120 - 0xd4];
    __m128 position;
    float yaw, pitch, roll;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition();
    virtual void* CreateSceneCamera(void* name);
    virtual void vf30();
    virtual Graphics::ISceneInstance* CreateScene();
    virtual void DestroyScene(void* scene);
    virtual int GetFrequency();
    virtual void vf40();
    virtual void SetWindowSize(int width, int height);
    virtual bool IsFullScreen();
    virtual void RequestRendererReload();
    virtual void UpdateFrame();
    virtual void RenderFrame();
    virtual void EndFrame();
    virtual void PresentRect();
    virtual void vf60();
    virtual void AdvanceApplicationTime(float dt);
    virtual void SetSceneTime(double time);
    virtual void SetApplicationTimePaused(bool paused);
    virtual void RegisterObject();
    virtual void UnregisterObject();
    virtual void CreateDebugBox();
    virtual void CreateDebugMesh();
    virtual Graphics::IBaseObject* CreateModelNode(const std::wstring& resource, const std::wstring& name, int, int, int);
    void AddOffscreenScene(Graphics::ISceneInstance* value);
};
}
extern Eclipse::IGraphicsInternal* g_graphics;

class SharedCharacterStage {
public:
    ECBase::ECDynArray<CCWayPoint*> GetObjectList();
};

class CCArea {
public:
    char pad0[0x62c];
    Graphics::ISceneInstance* scene;
    void ActivateSavingPrevious();
};

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

class GameModeController {
public:
    char pad0[0x5c];
    CameraRig* cameraRig;
};

class CCModule;
class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x114];
    GameModeController* gameModeController;
};

class CCModule {
public:
    char pad0[0x388];
    CCArea* overrideArea;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIPaperdoll {
public:
    void Teardown();
    void UpdateCamera(int preset);
    void Setup();
    char pad0[0x70];
    Graphics::IBaseObject* obj70;
    Graphics::IBaseObject* obj74;
    Multithreading::SynchSafePointer<void> field78;
    Renderer::Renderer* p80;
    Graphics::ISceneInstance* p84;
    GraphicsStructures::SceneCamera* unk88;
    char pad1[0x120 - 0x8c];
    Quaternion field_0x120;
    __m128 field_0x130;
    int field140;
};
}

// FUNCTION: 0x007BB890
void GUI::GUIPaperdoll::Setup()
{
    unsigned index = 0;
    Teardown();
    if (field140 == 1) {
        CCModule* module = g_clientExoApp->GetModule();
        p84 = module->overrideArea->scene;
        g_clientExoApp->gameModeController->cameraRig->SetCollisionMode(0, true);
        module = g_clientExoApp->GetModule();
        module->overrideArea->ActivateSavingPrevious();
        while (true) {
            module = g_clientExoApp->GetModule();
            unsigned count = reinterpret_cast<SharedCharacterStage*>(module->overrideArea)->GetObjectList().size();
            if (index >= count)
                break;
            module = g_clientExoApp->GetModule();
            CCWayPoint* waypoint = reinterpret_cast<SharedCharacterStage*>(module->overrideArea)->GetObjectList()[index];
            if (waypoint && waypoint->tag == L"char_chargen") {
                field_0x120 = Quaternion::FromYawPitchRoll(waypoint->yaw, waypoint->pitch, waypoint->roll);
                field_0x130 = waypoint->position;
                UpdateCamera(0);
                return;
            }
            ++index;
        }
        UpdateCamera(0);
        return;
    }
    if (field78.handle == 0)
        return;
    Eclipse::IGraphicsInternal* graphics = g_graphics;
    p80 = Renderer::Renderer::CreateForTexture(Graphics::GetDirectDriver(), field78);
    p80->SetClearColor(Color(0.0f, 0.0f, 0.0f, 1.0f));
    p80->SetFlag7C(false);
    p84 = g_graphics->CreateScene();
    unk88 = new GraphicsStructures::SceneCamera(ECBase::ECString(L"SceneCamera"), false, 0);
    p84->SetRenderer(p80);
    p84->SetCamera(unk88, true, true);
    obj70 = g_graphics->CreateModelNode(ECBase::ECString(L"el_lr_new_day2"), ECBase::ECString(L"paperdoll_lightrig"), 0, 0, 0);
    obj74 = g_graphics->CreateModelNode(ECBase::ECString(L"el_lp_outside_day"), ECBase::ECString(L"paperdoll_lightprobe"), 0, 0, 0);
    p84->AddObject(obj70, 1);
    p84->AddObject(obj74, 1);
    graphics->AddOffscreenScene(p84);
    UpdateCamera(0);
}
