#include "PCH/GUIPCH.h"
#include "GUI/GUIMap.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CCArea.h"
#include "ExploredAreaMap.h"
#include "SmartData/TokenManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DViewport.h"
#include "TexManager/TextureManager.h"
#include "Renderer/RenderContext.h"
#include "Quaternion.h"
#include "Math/Matrix4x4f.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/VertexStreamList.h"
#include <stdlib.h>

Messages::ClassInfo GUI::GUIMap::s_classInfo = {-1, 0};


namespace Renderer
{
void __cdecl SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot); // 0x00455DA0

void __cdecl BindMainRenderTarget(unsigned char flag); // 0x00456000
} // namespace Renderer

namespace
{
// a render-target texture keeps its Graphics::RenderTarget as the native texture
inline Graphics::RenderTarget *MaskRenderTarget(Graphics::TextureInternal *texture)
{
    return static_cast<Graphics::RenderTarget *>(texture->GetNativeTexture());
}

void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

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
        AxisVector3 scale;
        scale.x = brushScale;
        scale.y = brushScale;
        scale.z = 0.0f;
        float seed = pos[0] * 10.0 + pos[1];
        srand(*(unsigned int *)&seed);
        Quaternion q = Quaternion::FromYawPitchRoll((float)(rand() % 0x168), 0.0f, 0.0f);
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f *)brushRenderContext->partMatrix, &q.x, pos,
                                                         &scale.x);
        visibilityBrushMaterial->Render(brushBatch, brushRenderContext, 1);
    }
}

// FUNCTION: 0x0072F110
void GUI::GUIMap::BeginMaskRender(bool clear)
{
    if (!maskActive)
    {
        maskActive = true;
        Graphics::RenderTarget *view = MaskRenderTarget(holder.Get()->GetNativeTexture());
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
        MaskRenderTarget(holder.Get()->GetNativeTexture())->MarkUnbound();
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
void GUI::GUIMap::RegisterClass()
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

struct MaskVertex
{
    float x, y, z;
    unsigned color;
    float u, v;
};

const wchar_t *GUI::GUIMap::s_maskName = L"mapmask";

// FUNCTION: 0x0072F5D0
void GUI::GUIMap::CreateMaskResources()
{
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    maskViewport = driver->CreateViewport();
    static_cast<D3DDriver::D3DViewport *>(maskViewport)->Set(0, 0, 256, 256, 0.0f, 1.0f);
    visibilityBrushMaterial =
        static_cast<Graphics::MaterialObjectInstance *>(Graphics::MaterialObjectManager::Get()->CreateInstance(
            (void *)&static_cast<const ECBase::ECString &>(L"mapvisbrush")));
    fogBrushMaterial =
        static_cast<Graphics::MaterialObjectInstance *>(Graphics::MaterialObjectManager::Get()->CreateInstance(
            (void *)&static_cast<const ECBase::ECString &>(L"mapfogbrush")));
    holder = TexManager::TextureManager::Get()->CreateRenderTarget(&static_cast<const ECBase::ECString &>(s_maskName),
                                                                   256, 256, 1, 3, 1, 0, 0);
    brushRenderContext = new Renderer::RenderContext();
    GraphicsStructures::VertexElement elems[4];
    MaskVertex vertices[4];
    vertices[0].x = -0.5f;
    vertices[0].y = -0.5f;
    vertices[0].z = 0.0f;
    elems[0].type = 2;
    vertices[0].u = 0.0f;
    elems[0].usage = 0;
    vertices[0].v = 0.0f;
    elems[0].method = 0;
    vertices[1].x = 0.5f;
    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].usageIndex = 0;
    vertices[1].y = -0.5f;
    elems[1].type = 4;
    elems[1].usage = 10;
    vertices[1].z = 0.0f;
    elems[1].offset = 12;
    elems[1].method = 0;
    vertices[1].u = 1.0f;
    elems[1].stream = 0;
    vertices[1].v = 0.0f;
    elems[1].usageIndex = 0;
    elems[2].type = 1;
    vertices[2].z = 0.0f;
    elems[2].usage = 5;
    elems[2].offset = 16;
    vertices[2].x = -0.5f;
    elems[2].method = 0;
    elems[2].stream = 0;
    vertices[2].y = 0.5f;
    elems[2].usageIndex = 0;
    elems[3].stream = -1;
    vertices[2].u = 0.0f;
    vertices[0].color = -1;
    vertices[3].z = 0.0f;
    vertices[1].color = -1;
    vertices[2].color = -1;
    vertices[2].v = 1.0f;
    vertices[3].x = 0.5f;
    vertices[3].y = 0.5f;
    vertices[3].color = -1;
    vertices[3].u = 1.0f;
    vertices[3].v = 1.0f;
    brushVertexStream = driver->CreateVertexStream(vertices, sizeof(vertices), 2, 1, 0, 0);

    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    Renderer::VertexStreamEntry binding;
    binding.byteOffset = 0;
    binding.number = 0;
    binding.stride = sizeof(MaskVertex);
    binding.stream = brushVertexStream;
    streams.push_back(binding);
    brushBatch = driver->CreateBatch(&streams, 4, 1, 0, elems, 0);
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

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUI::GUIMap::Close()
{
    GUIScene::Close();
}
