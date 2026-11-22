#define NOMINMAX
#define DAO_USE_FULL_SCENE_INSTANCE
#include "GraphicsStructures/SceneCamera.h"
#undef DAO_USE_FULL_SCENE_INSTANCE
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "ResourceHandle.h"
#include "D3DDriver/D3DViewport.h"

// These two verified headers contain separate declarations for camera implementation details.
#define ICamera SceneInstanceCamera
#define Vector3 SceneInstanceVector3
#define Vector4f SceneInstanceVector4f
#define wstring SceneInstanceString
#include "Graphics/ISceneInstance.h"
#undef wstring
#undef Vector4f
#undef Vector3
#undef ICamera

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* text) : std::wstring(text) {}
    ECString FUN_004C3580(unsigned number) const;
};
}
ECBase::ECString FUN_004C35F0(const wchar_t* prefix, const ECBase::ECString& tag);

namespace Graphics {
class Texture;
class GraphicsDriver {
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
    virtual void vf38();
    virtual D3DDriver::D3DViewport* CreateViewport();
};
GraphicsDriver* GetDirectDriver();
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Eclipse {
class IGraphicsInternal {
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
    virtual Graphics::ISceneInstance* CreateScene();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual Graphics::IBaseObject* CreateModelNode(const ECBase::ECString& model, const ECBase::ECString& name, int, int, int);
    void AddOffscreenScene(Graphics::ISceneInstance* scene);
};
}
extern Eclipse::IGraphicsInternal* g_graphics;

namespace Multithreading {
template<> class SynchSafePointer<Graphics::Texture> : public ResourceHandle {
public:
    void Release();
    __forceinline ~SynchSafePointer() { Release(); }
};
}
namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<Graphics::Texture> CreateRenderTarget(
        const std::wstring& name, int width, int height, int format, int usage,
        unsigned char clear, unsigned char flagA, unsigned char flagB);
};
}

struct Color;
namespace Renderer {
class Renderer {
public:
    static Renderer* CreateForTexture(Graphics::GraphicsDriver* device, const ResourceHandle& texture);
    void SetClearColor(const Color& rgba);
    char pad0[0x7C];
    bool unk7C;
};
}
struct Color {
    float r, g, b, a;
    __forceinline Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification> class Attribute {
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(const T& value);
};
}
class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;
    __forceinline unsigned short GetType() const { return appearanceType; }
};
class MovementController {
public:
    void SetAppearanceType(unsigned short appearanceType, unsigned char gender);
};
class CCObject {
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void AddToScene(Graphics::ISceneInstance* scene);
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual bool SetModelLodLevel(int level);
    bool CreateAnimBase(int level);
    void SetUnavailableLevels(unsigned mask);
    void ResetFade();
};
class CCCreature : public CCObject {
public:
    char pad4[0xB8 - sizeof(CCObject)];
    ECBase::ECString tag;
    char padD4[0x4C0 - 0xD4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> portrait;
    char pad4C4[0x7B0 - 0x4C4];
    CAppearance* appearance;
    char pad7B4[0xA30 - 0x7B4];
    MovementController movement;
    char padA31[0xD20 - 0xA31];
    __forceinline const ECBase::ECString& GetTag() const { return tag; }
    __forceinline const CAppearance& GetAppearance() const { return *appearance; }
    unsigned char GetGender();
};
class AIMaster {
public:
    int ClearAILevel(CCObject* object);
};
class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;
    __forceinline AIMaster* GetAIMaster() const { return aiMaster; }
};
extern CClientExoApp* g_clientExoApp;

class PortraitRenderer {
public:
    ResourceHandle targetTexture;
    D3DDriver::D3DViewport* viewport;
    GraphicsStructures::SceneCamera* camera;
    Graphics::IBaseObject* lightRig;
    Graphics::IBaseObject* lightProbe;
    Graphics::ISceneInstance* scene;
    Renderer::Renderer* renderer;
    CCCreature creature;
    CCCreature* sourceCreature;
    unsigned char setUp;
    int cameraRow;
    ECBase::ECString textureName;
    char padD68[8];
    void Setup();
};

// FUNCTION: 0x007F3E20
void PortraitRenderer::Setup()
{
    if (setUp)
        return;
    setUp = 1;
    viewport = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->CreateViewport();
    viewport->Set(0, 0, 146, 146, 0.0f, 1.0f);
    camera = new GraphicsStructures::SceneCamera(&ECBase::ECString(L"SceneCamera"), false, 0);
    scene = g_graphics->CreateScene();

    static unsigned s_counter;
    static const wchar_t* s_namePrefix = L"portrait_";
    _ReadWriteBarrier();
    unsigned number = s_counter++;
    textureName = FUN_004C35F0(s_namePrefix, sourceCreature->GetTag()).FUN_004C3580(number);
    targetTexture = TexManager::TextureManager::Get()->CreateRenderTarget(
        textureName, 146, 146, 1, 3, 1, 0, 0);
    sourceCreature->portrait.Set(textureName);
    unsigned short appearanceType = sourceCreature->GetAppearance().GetType();
    creature.movement.SetAppearanceType(appearanceType, sourceCreature->GetGender());
    creature.CreateAnimBase(8);
    creature.SetUnavailableLevels(14);
    creature.SetModelLodLevel(0);
    g_clientExoApp->GetAIMaster()->ClearAILevel(&creature);
    if (scene) {
        lightRig = g_graphics->CreateModelNode(L"el_lr_new_day2", L"portrait_lightrig", 0, 0, 0);
        lightProbe = g_graphics->CreateModelNode(L"el_lp_outside_day", L"portrait_lightprobe", 0, 0, 0);
        scene->AddObject(lightRig, true);
        scene->AddObject(lightProbe, true);
        scene->SetCamera(camera, true, true);
        creature.ResetFade();
        creature.AddToScene(scene);
    }
    if (targetTexture.target) {
        Eclipse::IGraphicsInternal* graphics = g_graphics;
        renderer = Renderer::Renderer::CreateForTexture(Graphics::GetDirectDriver(), targetTexture);
        renderer->unk7C = false;
        renderer->SetClearColor(Color(0.0f, 0.0f, 0.0f, 0.0f));
        scene->offscreenTarget = renderer;
        scene->drawEnabled = false;
        scene->unk8C = true;
        graphics->AddOffscreenScene(scene);
    }
}

