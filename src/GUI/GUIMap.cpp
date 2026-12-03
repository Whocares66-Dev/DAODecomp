// The original translation unit of the object 0x0072DFD0..0x007301A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIMainMenu.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "GUI/GUISystem.h"
#include "TutorialControl.h"
#pragma warning(disable : 4716) // RegisterClass inherits an int return type,

// but the original returns no value.

namespace GUI
{
Messages::ClassInfo GUIMainMenu::s_classInfo = {-1, 0};

static __forceinline Messages::ClassInfo *SceneClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}

} // namespace GUI

#include "SmartData/TokenManager.h"
#include "GUI/GUIDeath.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace

#include "GUI/GUIStartMenu.h"
#include "IGUISystem.h"

namespace GUI
{
Messages::ClassInfo GUIStartMenu::s_classInfo = {-1, 0};

}

#include "CClientOptions.h"
#include "GUI/GUIOptions.h"

extern CClientOptions *g_ClientOptions;

#include "GUI/GUIWorldMap.h"
#include "GUI/GUIBookback.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"

extern GUI::ScaleformManager *g_scaleformManager;

namespace GUI
{
Messages::ClassInfo GUIWorldMap::s_classInfo = {-1, 0};

}

#include "GUI/GUIMap.h"
#include "GUI/DragonAgeGUISystem.h"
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
#include "CCParty.h"
#include "CCArea.h"
#include "ExploredAreaMap.h"
#include <stdlib.h>

Messages::ClassInfo GUI::GUIMap::s_classInfo = {-1, 0};

namespace Renderer
{
void __cdecl SetRenderTarget(void *view, unsigned int slot); // 0x00455DA0

void __cdecl BindMainRenderTarget(unsigned char flag); // 0x00456000

} // namespace Renderer

#include "GUI/GUISkills.h"

namespace GUI
{
Messages::ClassInfo GUISkills::s_classInfo = {-1, 0};

}

#include "GUI/GUISpellsTalents.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"

Messages::ClassInfo GUI::GUISpellsTalents::s_classInfo = {-1, 0};

// Folded with GUITactics::Close at 0x0072DB00.
void GUI::GUISpellsTalents::Close()
{
    GUIScene::Close();
}

namespace GUI
{
// FUNCTION: 0x0072DFD0
GUIMainMenu::GUIMainMenu() : GUIScene(L"MainMenu", L"MainMenu", 5, 0, 0x20)
{
}

// FUNCTION: 0x0072E090
GUIMainMenu::~GUIMainMenu()
{
}

// FUNCTION: 0x0072E0E0
Messages::ClassInfo *GUIMainMenu::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072E130
void GUIMainMenu::OnShow()
{
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->field_0x498 != 0)
        {
            CCModule *module = g_clientExoApp->GetModule();
            module->field_0x498->SetEnabled(false);
        }
    }
    system->HideHud();
    GUIScene::OnShow();
}

// FUNCTION: 0x0072E190
int GUIMainMenu::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x0072E190): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072E1D0
SmartData::SmartObject *GUIMainMenu::Clone()
{
    return new GUIMainMenu(*this);
}

} // namespace GUI

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    deathHint.Set(LocString());
}

// FUNCTION: 0x0072E2C0
GUI::GUIDeath::~GUIDeath()
{
}

Messages::ClassInfo GUI::GUIDeath::s_classInfo = {-1, 0};

// From src/GUI/0x0072E370_GUI_GUIDeath_GetClassInfo.cpp
// FUNCTION: 0x0072E370
Messages::ClassInfo *GUI::GUIDeath::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0072E3A0_GUI_GUIDeath_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x0072E3A0
int GUI::GUIDeath::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072E3A0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072E3E0
GUI::GUIDeath::GUIDeath(const GUIDeath &other) : GUIScene(other), deathHint(other.deathHint)
{
}

// FUNCTION: 0x0072E460
SmartData::SmartObject *GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath() : GUIScene(L"DeathScreen", L"DeathScreen", 5, 0, 0), deathHint(LocString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIDeath", this);
    RegisterMember(this, L"DeathHint", &deathHint);
}

#pragma warning(pop)

namespace GUI
{
// FUNCTION: 0x0072E6C0
void GUIStartMenu::Close()
{
    GUIScene::Close();
    g_clientExoApp->GetGUISystem()->UncacheScene(0x12);
}

// FUNCTION: 0x0072E6E0
GUIStartMenu::~GUIStartMenu()
{
}

// FUNCTION: 0x0072E790
Messages::ClassInfo *GUIStartMenu::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072E7C0
int GUIStartMenu::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x0072E7C0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072E800
GUIStartMenu::GUIStartMenu(const GUIStartMenu &other) : GUIScene(other), data(other.data)
{
}

// FUNCTION: 0x0072E880
SmartData::SmartObject *GUIStartMenu::Clone()
{
    return new GUIStartMenu(*this);
}

// FUNCTION: 0x0072E910
GUIStartMenu::GUIStartMenu() : GUIScene(L"StartMenu", L"startmenu2", 3, 0, 0), data()
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIStartMenu", this);
}

} // namespace GUI

// FUNCTION: 0x0072EA80
GUI::GUIOptions::GUIOptions() : GUIScene(L"Options", L"OptionsMenu", 6, 0, 0)
{
}

// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}

Messages::ClassInfo GUI::GUIOptions::s_classInfo = {-1, 0};

// From src/GUI/0x0072EB90_GUI_GUIOptions_GetClassInfo.cpp
// FUNCTION: 0x0072EB90
Messages::ClassInfo *GUI::GUIOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}

// FUNCTION: 0x0072EC00
void GUI::GUIOptions::Close()
{
    g_ClientOptions->RevertAll();
    GUI::GUIScene::Close();
}

// FUNCTION: 0x0072EC20
int GUI::GUIOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072EC20): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072EC60
SmartData::SmartObject *GUI::GUIOptions::Clone()
{
    return new GUIOptions(*this);
}

namespace GUI
{
// FUNCTION: 0x0072ECE0
GUIWorldMap::GUIWorldMap() : GUIScene(L"WorldMap", L"WorldMap", 3, 8, 0x10)
{
}

// FUNCTION: 0x0072EDA0
GUIWorldMap::~GUIWorldMap()
{
}

// FUNCTION: 0x0072EDC0
bool GUIWorldMap::PollTravelDone()
{
    char travelling = 0;
    volatile char fallback = 0;
    GuiMovie *movie = g_scaleformManager->FindMovie(L"WorldMap");
    if (movie != 0)
    {
        GFxValue result;
        if (movie->Invoke("WorldMap.GetTravelling", &result, 0, 0))
        {
            travelling = result.GetBool();
        }
        bool ok = movie->Invoke("WorldMap.GetAnimating", &result, 0, 0);
        char animating = ok ? result.GetBool() : fallback;
        if (travelling != 0)
        {
            if (animating == 0)
            {
                movie->Invoke("WorldMap.AreaLoadedNotify", &result, 0, 0);
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0072EEF0
Messages::ClassInfo *GUIWorldMap::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072EF40
void GUIWorldMap::Close()
{
    GUIScene::Close();
    GUIBookback *bookback = static_cast<GUIBookback *>(g_clientExoApp->GetGUISystem()->Scene(0x3b));
    if (bookback != 0)
    {
        bookback->SetShowBlack(false);
    }
}

// FUNCTION: 0x0072EF70
int GUIWorldMap::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x0072EF70): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072EFB0
SmartData::SmartObject *GUIWorldMap::Clone()
{
    return new GUIWorldMap(*this);
}

} // namespace GUI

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
} // HACK(0x0072F3B0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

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
    static const wchar_t *s_maskName = L"mapmask";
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

    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> streams(0);
    D3DDriver::VertexStreamBinding binding;
    binding.offset = 0;
    binding.number = 0;
    binding.stride = sizeof(MaskVertex);
    binding.stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(brushVertexStream);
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

namespace GUI
{
// FUNCTION: 0x0072FB10
GUISkills::~GUISkills()
{
}

// FUNCTION: 0x0072FB60
Messages::ClassInfo *GUISkills::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072FBB0
void GUISkills::OnShow()
{
    filename.Set("abilities");
    DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->GetGUISystem());
    if (system != 0)
    {
        system->attr248.Set(3);
    }
    GUIScene::OnShow();
}

// The executable leaves eax as is when registration is skipped.
#pragma warning(push)
#pragma warning(disable : 4715)

// FUNCTION: 0x0072FC50
int GUISkills::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072FC50): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

// FUNCTION: 0x0072FC90
SmartData::SmartObject *GUISkills::Clone()
{
    return new GUISkills(*this);
}

// FUNCTION: 0x0072FD10
GUISkills::GUISkills() : GUIScene(L"Skills", L"skills", 3, 10, 4)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUISkills", this);
}

} // namespace GUI

// FUNCTION: 0x0072FE30
GUI::GUISpellsTalents::~GUISpellsTalents()
{
}

// FUNCTION: 0x0072FE80
Messages::ClassInfo *GUI::GUISpellsTalents::GetClassInfo()
{
    return StaticClassInfo();
}

#pragma warning(disable : 4715)

// FUNCTION: 0x0072FED0
int GUI::GUISpellsTalents::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            return SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x0072FED0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072FF10
void GUI::GUISpellsTalents::OnShow()
{
    DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0)
    {
        id = -1;
    }
    else
    {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        filename.Set("abilities");
        CCCreatureStats *stats = creature->stats.Get();
        if (stats->ClassHasMana())
        {
            if (system != 0)
            {
                system->attr248.Set(2);
            }
        }
        else
        {
            if (system != 0)
            {
                system->attr248.Set(1);
            }
        }
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00730000
SmartData::SmartObject *GUI::GUISpellsTalents::Clone()
{
    return new GUISpellsTalents(*this);
}

// FUNCTION: 0x00730080
GUI::GUISpellsTalents::GUISpellsTalents() : GUIScene(L"SpellsTalents", L"", 3, 10, 4)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUISpellsTalents", this);
}

// the exe folds these bodies with GUI::GUITactics::Close (0x0072DB00)
void GUI::GUIMap::Close()
{
    GUIScene::Close();
}

void GUI::GUISkills::Close()
{
    GUIScene::Close();
}
