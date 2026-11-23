// Candidate for 0x00527C70 Eclipse::IGraphicsInternal::StopRenderer.

#define NOMINMAX
#define _interlockedbittestandset windows_bittestandset
#define _interlockedbittestandreset windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Multithreading/SynchSafeDeleteQueue.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// Each recovered header supplies its own partial library declarations.
// Scope those dependencies to the header that uses their layout.
#define std MaterialManagerLibrary
#include "Graphics/MaterialManager.h"
#undef std

#define std MaterialObjectLibrary
#define Multithreading MaterialObjectThreading
#define IMemoryFootprint MaterialObjectMemoryFootprint
#include "Graphics/MaterialObjectManager.h"
#undef IMemoryFootprint
#undef Multithreading
#undef std

#include <utility>
namespace SceneLibrary { using ::std::pair; }
#define std SceneLibrary
#define Multithreading SceneThreading
#include "Graphics/ISceneInstance.h"
#undef Multithreading
#undef std

#define std FrameBufferLibrary
#define Core FrameBufferCore
#define ECBase FrameBufferBase
#define SynchSafePointer FrameBufferSafePointer
#define SafePointer FrameBufferPointerBase
#define ResourceHandle FrameBufferResourceHandle
#define IGraphicsInternal FrameBufferGraphicsView
#define ICameraInternal FrameBufferCameraView
#define TextureManager FrameBufferTextureManager
#include "Renderer/FrameBufferEffects.h"
#undef TextureManager
#undef ICameraInternal
#undef IGraphicsInternal
#undef ResourceHandle
#undef SafePointer
#undef SynchSafePointer
#undef ECBase
#undef Core
#undef std
namespace Renderer {
    namespace ShadowMaps { void Shutdown(); }
    void ShutdownUmbra();
    void ReleaseDriverManagerObject();
    class Renderer { public: static void Destroy(void* obj); };
    class ScaleformRenderer {
    public:
        void ReleaseShaders();
        char pad0[8];
        class Hook* hook;
    };
    typedef void (__fastcall *HookFn)(void* self, int edx);
    class Hook { public: char pad0[4]; HookFn fn; };
}

namespace GraphicsStructures {
    void ShutdownPrimitives();
    void DestroyParticleVertexPools();
    class GraphicsStructuresManager {
    public:
        static GraphicsStructuresManager* Get();
        static void Destroy();
        virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
        virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
        virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
        virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
        virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
        virtual void s25(); virtual void s26();
    };
}


namespace TexManager { class TextureManager { public: static void DestroyInstance(); }; }

namespace D3DDriver {
    class D3DGraphicsDriverManager {
    public:
        static D3DGraphicsDriverManager* Get();
        virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    };
}

namespace Eclipse {
class SlotObj { public: virtual void slot0(int); };
class Ctrl {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void slot27(void* p);
};

class IGraphicsInternal {
public:
    bool StopRenderer();

    char pad0[0x58];
    Graphics::ISceneInstance* scene58;
    Renderer::Renderer* renderer5C;
    void* overlay60;
    char pad1[0xb8 - 0x64];
    SlotObj* fieldB8;
    void* objBC;
    Ctrl* fieldC0;
    char pad2[0xf0 - 0xc4];
    Renderer::ScaleformRenderer* fieldF0;
    char pad3[0x104 - 0xf4];
    SlotObj* objD;
    void* objE;
    Graphics::MaterialObjectInstance* vignetteMaterial;
    void* vignetteMesh;
    char pad4[0x158 - 0x114];
    SlotObj* field158;
};
}

// FUNCTION: 0x00527C70
bool Eclipse::IGraphicsInternal::StopRenderer()
{
    Renderer::ShadowMaps::Shutdown();
    Renderer::ShutdownUmbra();
    if (field158 != 0) {
        field158->slot0(1);
        field158 = 0;
    }
    if (fieldF0 != 0) {
        fieldF0->ReleaseShaders();
        fieldF0->hook->fn(fieldF0, 0);
        fieldF0 = 0;
    }
    if (objE != 0) {
        fieldC0->slot27(objE);
        objE = 0;
    }
    if (objD != 0) {
        objD->slot0(1);
        objD = 0;
    }
    if (vignetteMesh != 0) {
        fieldC0->slot27(vignetteMesh);
        vignetteMesh = 0;
    }
    if (vignetteMaterial != 0) {
        reinterpret_cast<SlotObj*>(vignetteMaterial)->slot0(1);
        vignetteMaterial = 0;
    }
    GraphicsStructures::ShutdownPrimitives();
    GraphicsStructures::DestroyParticleVertexPools();
    if (overlay60 != 0)
        Renderer::Renderer::Destroy(overlay60);
    if (scene58 != 0) {
        Graphics::ISceneInstance::Destroy(scene58);
        scene58 = 0;
    }
    if (renderer5C != 0)
        Renderer::Renderer::Destroy(renderer5C);
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0)
        GraphicsStructures::GraphicsStructuresManager::Get()->s26();
    Graphics::MaterialManager::Get()->ReleaseAll();
    Renderer::FrameBufferEffects::Shutdown();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
    Multithreading::SynchSafeDeleteQueue::Get()->flag = true;
    TexManager::TextureManager::DestroyInstance();
    objBC = 0;
    fieldC0 = 0;
    D3DDriver::D3DGraphicsDriverManager::Get()->s2();
    if (fieldB8 != 0)
        fieldB8->slot0(1);
    Renderer::ReleaseDriverManagerObject();
    GraphicsStructures::GraphicsStructuresManager::Destroy();
    D3DDriver::D3DGraphicsDriverManager::Get()->s4();
    Graphics::MaterialObjectManager::Get()->Clear();
    return true;
}
