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
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f *)unkE4->partMatrix, &q.x, pos, &scale.x);
        unkD8->Render(unkD4, unkE4, (void *)1);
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
        driver->vfunction68(unkE0);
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
    if (unkD4 != 0)
    {
        driver->DestroyBatch(unkD4);
        unkD4 = 0;
    }
    if (unkD0 != 0)
    {
        driver->DestroyStream(unkD0);
        unkD0 = 0;
    }
    if (unkE0 != 0)
    {
        driver->DestroyViewport(unkE0);
        unkE0 = 0;
    }
    if (unkE4 != 0)
    {
        ::operator delete(unkE4);
        unkE4 = 0;
    }
    if (unkDC != 0)
    {
        delete unkDC;
        unkDC = 0;
    }
    if (unkD8 != 0)
    {
        delete unkD8;
        unkD8 = 0;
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
    unkD0 = other.unkD0;
    unkD4 = other.unkD4;
    unkD8 = other.unkD8;
    unkDC = other.unkDC;
    unkE0 = other.unkE0;
    unkE4 = other.unkE4;
}

// FUNCTION: 0x0072F9A0
SmartData::SmartObject *GUI::GUIMap::Clone()
{
    return new GUIMap(*this);
}

// FUNCTION: 0x0072FA10
GUI::GUIMap::GUIMap() : GUIScene(L"Map", L"Map", 3, 10, 0), maskActive(false), brushScale(0.0f), holder(0)
{
    unkD0 = 0;
    unkD4 = 0;
    unkD8 = 0;
    unkDC = 0;
    unkE0 = 0;
    unkE4 = 0;
    CreateMaskResources();
}
