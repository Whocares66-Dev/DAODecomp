#include "GUI/GUIMap.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/MaterialObjectInstance.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/RenderContext.h"
#include "Quaternion.h"
#include "Math/Matrix4x4f.h"
#include "ECBase/ECDynArray.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCArea.h"
#include "ExploredAreaMap.h"
#include <stdlib.h>

#pragma warning(disable : 4716)

namespace Renderer
{
void __cdecl SetRenderTarget(void *view, unsigned int slot); // 0x00455DA0
void __cdecl BindMainRenderTarget(unsigned char flag);       // 0x00456000
} // namespace Renderer

// FUNCTION: 0x0072F030
void GUI::GUIMap::SetBrushScale(float scale)
{
    brushScale = scale;
}

// FUNCTION: 0x0072F040
void GUI::GUIMap::StampBrush(float *pos)
{
    if (maskActive)
    {
        Quaternion q;
        AxisVector3 scale;
        scale.x = brushScale;
        scale.y = brushScale;
        scale.z = 0.0f;
        float seed = pos[0] * 10.0 + pos[1];
        srand(*(unsigned int *)&seed);
        Quaternion::FromYawPitchRoll(&q, (float)(rand() % 0x168), 0.0f, 0.0f);
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f *)brushRenderContext->partMatrix, &q.x, pos,
                                                         &scale.x);
        visibilityBrushMaterial->Render(brushBatch, brushRenderContext, (void *)1);
    }
}

// FUNCTION: 0x0072F110
void GUI::GUIMap::BeginMaskRender(bool clear)
{
    if (!maskActive)
    {
        maskActive = true;
        void *view = holder.Get()->GetNativeTexture()->GetNativeTexture();
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        Renderer::SetRenderTarget(view, 0);
        if (clear)
        {
            driver->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            driver->Clear(1);
        }
        driver->ApplyViewport(maskViewport);
    }
}

// FUNCTION: 0x0072F1B0
void GUI::GUIMap::EndMaskRender()
{
    if (maskActive)
    {
        maskActive = false;
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        static_cast<Graphics::RenderTarget *>(holder.Get()->GetNativeTexture()->GetNativeTexture())->MarkUnbound();
        Renderer::BindMainRenderTarget(1);
        driver->SetRenderState(0x21, 0x2e);
    }
}

// FUNCTION: 0x0072F220
void GUI::GUIMap::ReleaseMaskResources()
{
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (brushBatch != 0)
    {
        driver->DestroyBatch(brushBatch);
        brushBatch = 0;
    }
    if (brushVertexStream != 0)
    {
        driver->DestroyStream(brushVertexStream);
        brushVertexStream = 0;
    }
    if (maskViewport != 0)
    {
        driver->DestroyViewport(maskViewport);
        maskViewport = 0;
    }
    if (brushRenderContext != 0)
    {
        ::operator delete(brushRenderContext);
        brushRenderContext = 0;
    }
    if (fogBrushMaterial != 0)
    {
        delete fogBrushMaterial;
        fogBrushMaterial = 0;
    }
    if (visibilityBrushMaterial != 0)
    {
        delete visibilityBrushMaterial;
        visibilityBrushMaterial = 0;
    }
}

// FUNCTION: 0x0072F2D0
GUI::GUIMap::~GUIMap()
{
    ReleaseMaskResources();
}

// FUNCTION: 0x0072F380
Messages::ClassInfo *GUI::GUIMap::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072F3B0
int GUI::GUIMap::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072F410
void GUI::GUIMap::OnShow()
{
    GUIScene::OnShow();
    CCParty *party = g_clientExoApp->GetParty();
    ECBase::ECDynArray<unsigned int> tracked(*party->trackedCreatures.GetValueAddress());
    tracked.push_back((unsigned int)g_clientExoApp->GetControlledCreatureId());
    GUI::DragonAgeGUISystem *sys = (GUI::DragonAgeGUISystem *)system;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (sys != 0 && area != 0)
    {
        sys->UpdateSharedMapCreatures(0xf, &tracked, -1.0f);
    }
    if (area != 0)
    {
        ExploredAreaMap *m = area->exploredMap;
        if (m != 0)
        {
            m->UpdateMapNoteVisibility();
            m->RequestMaskRepaint();
        }
    }
}

// FUNCTION: 0x0072F4F0
GUI::GUIMap::GUIMap(const GUIMap &other)
    : GUIScene(other), maskActive(other.maskActive), brushScale(other.brushScale), holder(other.holder)
{
    brushVertexStream = other.brushVertexStream;
    brushBatch = other.brushBatch;
    visibilityBrushMaterial = other.visibilityBrushMaterial;
    fogBrushMaterial = other.fogBrushMaterial;
    maskViewport = other.maskViewport;
    brushRenderContext = other.brushRenderContext;
}

// FUNCTION: 0x0072F9A0
SmartData::SmartObject *GUI::GUIMap::Clone()
{
    return new GUIMap(*this);
}

// FUNCTION: 0x0072FA10
GUI::GUIMap::GUIMap() : GUIScene(L"Map", L"Map", 3, 10, 0), maskActive(false), brushScale(0.0f), holder(0)
{
    brushVertexStream = 0;
    brushBatch = 0;
    visibilityBrushMaterial = 0;
    fogBrushMaterial = 0;
    maskViewport = 0;
    brushRenderContext = 0;
    CreateMaskResources();
}
