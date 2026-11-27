#include "Eclipse/IGraphicsInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "Renderer/Renderer.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/ShadowMaps.h"

extern bool g_multiProcessorMode;
extern bool g_fullscreen;
extern ECBase::ECString g_emptyString;

namespace GraphicsStructures {
void CreateParticleVertexPools();
void InitializePrimitives(Graphics::GraphicsDriver* driver, Font* font, int segments);
}
namespace Renderer {
void SetLowEndHardwareMode(bool enabled);
void AutoDetectVideoSettings();
void InitUmbra(bool toolset);
Renderer* CreateRenderer(Graphics::GraphicsDriver*, HWND, const ECBase::ECString*, unsigned, unsigned, int, int, bool, bool, bool, int);
Renderer* CreateOverlayRenderer(Renderer*);
void SelectDepthPath();
}

static __forceinline Graphics::MaterialObjectInstance* CreateMaterial(Graphics::MaterialObjectManager* manager, const ECBase::ECString& name)
{
    return static_cast<Graphics::MaterialObjectInstance*>(manager->CreateInstance(const_cast<ECBase::ECString*>(&name)));
}

static __forceinline void SetClearFlags(Renderer::Renderer* renderer, const unsigned& flags)
{
    renderer->SetClearFlags(const_cast<unsigned*>(&flags));
}

// FUNCTION: 0x00529C70
bool Eclipse::IGraphicsInternal::StartRenderer(unsigned window, unsigned width, unsigned height, bool fullscreen, bool a5, int a6)
{
    GraphicsStructures::GraphicsStructuresManager::Create();
    directDriver = D3DDriver::D3DGraphicsDriverManager::Get()->AcquireGraphicsDriver(
        reinterpret_cast<HWND>(window), &width, &height, 0, !fullscreen, true, true, a5, 1, a6);
    if (!directDriver)
        return false;

    if (!directDriver->vfunction42()->SupportsShaderModel(2))
        return false;

    bool lowEnd = !directDriver->vfunction42()->SupportsShaderModel(3);
    Renderer::SetLowEndHardwareMode(lowEnd);
    Renderer::AutoDetectVideoSettings();

    threadedDriver = new Renderer::ThreadedGraphicsDriver(directDriver);
    renderThreadDriver = directDriver;
    if (g_multiProcessorMode)
        submitDriver = threadedDriver;
    else
        submitDriver = directDriver;

    Renderer::InitUmbra(gameRenderingFlag == 0);
    Renderer::FrameBufferEffects::Startup(directDriver, &g_emptyString);
    Renderer::ShadowMaps::Create();
    Graphics::MaterialManager::Get()->LoadStandardMaterials();
    GraphicsStructures::CreateParticleVertexPools();

    renderer = Renderer::CreateRenderer(
        directDriver, reinterpret_cast<HWND>(window), &ECBase::ECString(L"MainRenderTexture"), width, height, 0, 0x21, true, true, false, 0);

    GraphicsStructures::Font* font = renderer->unk3C;
    GraphicsStructures::InitializePrimitives(directDriver, font, 0xf);
    SetClearFlags(renderer, 3);

    DisplaySettings settings = directDriver->GetDisplaySettings();
    width = settings.width;
    height = settings.height;

    overlay60 = Renderer::CreateOverlayRenderer(renderer);
    if (!renderer)
        return false;

    SetWindowSize(width, height);
    g_fullscreen = fullscreen;
    f_c4 = fullscreen;

    if (gameRenderingFlag != 0) {
        field158 = new Renderer::SubmissionQueueNULL();
        fieldF0 = new Renderer::ScaleformRenderer();

        if (objD)
            delete static_cast<Graphics::MaterialObjectInstance*>(objD);
        Graphics::MaterialObjectManager* mom = Graphics::MaterialObjectManager::Get();
        objD = CreateMaterial(mom, L"MixGUI");

        if (vignetteMaterial)
            delete vignetteMaterial;
        vignetteMaterial = CreateMaterial(mom, L"VignetteGUI");

        BuildMixGuiQuad();
        BuildVignetteMesh();

        if (Multithreading::ThreadManager::Get()->IsMultithreaded()) {
            unk118 = new Renderer::RenderCommandProcessorTask(static_cast<Renderer::ThreadedGraphicsDriver*>(threadedDriver));
            Multithreading::ThreadManager::Get()->QueueTask(unk118, 0);
        } else {
            unk118 = 0;
        }
    }

    Renderer::SelectDepthPath();
    return true;
}
