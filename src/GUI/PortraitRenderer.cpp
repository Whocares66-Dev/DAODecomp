#include "Renderer/Renderer.h"
#include "PortraitRenderer.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "C2DASource.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "ECFileAccess/Aliases.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/SceneCamera.h"
#include "PortraitProperties.h"
#include "Renderer/ShaderParameter.h"
#include "SaveGame.h"
#include "ScriptVariableKey.h"
#include "TexManager/TextureManager.h"

extern CRules *g_rules;
extern Eclipse::IGraphicsInternal *g_graphics;
extern ECBase::ECString g_TagPaperdoll, g_TagPlayer;

namespace Graphics
{
GraphicsDriver *GetDirectDriver();
}

bool SetModelGoreThreshold(AnimBaseWield *model, float goreLevel);

static __forceinline const CAppearance &GetAppearance(const CCCreature *c)
{
    return *c->appearance;
}

static __forceinline ECBase::ECString *GetTag(CCCreature *c)
{
    return &c->tagText;
}

static __forceinline const ECBase::ECString *CameraName(const ECBase::ECString &name)
{
    return &name;
}

static __forceinline const wchar_t *FindAliasPath(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name).c_str();
}

static __forceinline const wchar_t *CharacterFolder(const CClientExoApp *app)
{
    const SaveGame &save = *app->saveGame;
    return save.characterFolderName.c_str();
}

namespace
{
struct ClearColorValue : Renderer::ClearColor
{
    __forceinline ClearColorValue(float red, float green, float blue, float alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};
} // namespace

// FUNCTION: 0x007F3120
void PortraitRenderer::UpdateGraphicsObject()
{
    if (renderer != 0)
        renderer->SaveQueuedScreenshots();
}

// FUNCTION: 0x007F3740
void PortraitRenderer::ReadPortraitRow()
{
    int ival = 1;
    float fval = 0.0f;
    int i = ival;
    ECBase::ECString *tag = GetTag(sourceCreature);
    if (*tag != &g_TagPlayer)
    {
        C2DASource *table = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(7));
        if (table != 0)
        {
            ECBase::ECString name;
            int count = table->vf14();
            i = 1;
            if (1 < count)
            {
                do
                {
                    if (table->GetStringByRowIndex(i, 0x88578372, &name) == 1)
                    {
                        ECBase::ECString *sourceTag = GetTag(sourceCreature);
                        if (name.ToLowerAscii() == sourceTag->ToLowerAscii())
                        {
                            cameraRow = i;
                            break;
                        }
                    }
                    ++i;
                } while (i < count);
            }
            table->GetIntByRowIndex(cameraRow, 0xc9210008, &ival);
            table->GetFloatByRowIndex(cameraRow, 0x39950924, &fval);
        }
    }
    sourceCreature->portraitProperties.Get()->portraitTint.Set((float)ival);
    sourceCreature->portraitProperties.Get()->expressionTime = fval;
    sourceCreature->portraitProperties.NotifyObservers();
}

// FUNCTION: 0x007F3950
void PortraitRenderer::Release()
{
    if (creature.HasAnimationModel())
        creature.ResetVisualState();
    if (renderer != 0)
    {
        Renderer::Renderer::Destroy(renderer);
        renderer = 0;
    }
    if (lightProbe != 0)
    {
        if (scene != 0)
            scene->RemoveObject(lightProbe, false);
        if (lightProbe != 0)
            delete lightProbe;
        lightProbe = 0;
    }
    if (lightRig != 0)
    {
        Graphics::ISceneInstance *currentScene = scene;
        if (currentScene != 0)
            currentScene->RemoveObject(lightRig, false);
        if (lightRig != 0)
            delete lightRig;
        lightRig = 0;
    }
    if (scene != 0)
    {
        if (g_graphics != 0)
        {
            g_graphics->RemoveOffscreenScene(scene);
            if (g_graphics != 0)
                g_graphics->DestroyScene(scene);
        }
        scene = 0;
    }
    sourceCreature->portrait.Set(L"");
    sourceCreature->portrait.NotifyObservers();
    camera = 0;
    if (viewport != 0)
    {
        Graphics::GetSubmitDriver()->DestroyViewport(viewport);
        viewport = 0;
    }
}

// FUNCTION: 0x007F3AB0
void PortraitRenderer::SavePortraitImage(const wchar_t *name)
{
    ECBase::ECString path("hero");
    CClientExoApp *const app = g_clientExoApp;
    if (app != 0 && app->GetParty() != 0 && 0 != app->saveGame)
    {
        ECBase::ECString &fileName = path;
        if (name != 0)
        {
            fileName.Assign(name);
        }
        else
        {
            const SaveGame *save = g_clientExoApp->saveGame;
            fileName = save->characterFolderName;
            fileName.append("_portrait.png");
        }
        if (renderer != 0 && sourceCreature != 0)
        {
            ECBase::ECString result;
            ECBase::ECString::Format(&result, L"%ls%ls\\%ls", FindAliasPath(L"PLAYERS"), CharacterFolder(app),
                                     path.c_str());
            renderer->QueueScreenshot(
                Renderer::ShaderParameter(result, 3, 0, Renderer::ShaderParameter::Vec4I(), 0, 1, -1));
        }
    }
}

// FUNCTION: 0x007F3D00
PortraitRenderer::~PortraitRenderer()
{
    Release();
}

// FUNCTION: 0x007F3D80
PortraitRenderer::PortraitRenderer(void *owner)
    : targetTexture(0), viewport(0), camera(0), lightRig(0), lightProbe(0), scene(0), renderer(0), creature(-1, 0, 1),
      sourceCreature(static_cast<CCCreature *>(owner)), setUp(0), cameraRow(1)
{
    ReadPortraitRow();
}

// FUNCTION: 0x007F3E20
void PortraitRenderer::Setup()
{
    if (setUp)
        return;
    setUp = 1;
    viewport = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->CreateViewport();
    static_cast<D3DDriver::D3DViewport *>(viewport)->Set(0, 0, 146, 146, 0.0f, 1.0f);
    camera = new GraphicsStructures::SceneCamera(CameraName(L"SceneCamera"), false, 0);
    scene = g_graphics->CreateScene();

    static unsigned s_counter;
    static const wchar_t *s_namePrefix = L"portrait_";
    _ReadWriteBarrier();
    unsigned number = s_counter++;
    textureName = (s_namePrefix + *GetTag(sourceCreature)) + (unsigned long)number;
    targetTexture = TexManager::TextureManager::Get()->CreateRenderTarget(&textureName, 146, 146, 1, 3, 1, 0, 0);
    sourceCreature->portrait.Set(textureName);
    unsigned short appearanceType = GetAppearance(sourceCreature).GetAppearanceType();
    creature.movementController.SetAppearanceType(appearanceType, sourceCreature->GetGender());
    creature.CreateAnimBase(8);
    creature.SetUnavailableLevels(14);
    creature.SetModelLodLevel(0);
    g_clientExoApp->aiMaster->ClearAILevel(&creature);
    if (scene)
    {
        lightRig = g_graphics->CreateModelNode(L"el_lr_new_day2", L"portrait_lightrig", 0, 0, 0);
        lightProbe = g_graphics->CreateModelNode(L"el_lp_outside_day", L"portrait_lightprobe", 0, 0, 0);
        scene->AddObject(lightRig, true);
        scene->AddObject(lightProbe, true);
        scene->SetCamera(camera, true, true);
        creature.ResetFade();
        creature.AddToScene(scene);
    }
    if (targetTexture.target)
    {
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        renderer = Renderer::Renderer::CreateForTexture(
            Graphics::GetDirectDriver(),
            reinterpret_cast<const Multithreading::SynchSafePointer<void> &>(targetTexture));
        renderer->flag7C = false;
        renderer->SetClearColor(ClearColorValue(0.0f, 0.0f, 0.0f, 0.0f));
        scene->offscreenTarget = renderer;
        scene->drawEnabled = false;
        scene->unk8C = true;
        graphics->AddOffscreenScene(scene);
    }
}

// FUNCTION: 0x007F4440
void PortraitRenderer::RefreshClone(CAppearance *appearance)
{
    static float s_expressionTimeOverride;
    if (sourceCreature != 0 && scene != 0)
    {
        if (appearance == 0)
        {
            appearance = sourceCreature->appearance;
        }
        __declspec(align(16)) CAppearance local(*appearance);
        local.SetSlotBaseItem(5, 0xffff);
        local.SetSlotVariation(5, 0xff);
        local.SetSlotBaseItem(3, 0xffff);
        local.SetSlotVariation(3, 0xff);
        local.SetSlotBaseItem(4, 0xffff);
        local.SetSlotVariation(4, 0xff);
        unsigned short appearanceType = GetAppearance(sourceCreature).GetAppearanceType();
        creature.movementController.SetAppearanceType(appearanceType, sourceCreature->GetGender());
        creature.CreateAnimBase(8);
        creature.SetUnavailableLevels(0xe);
        creature.SetModelLodLevel(0);
        ScriptVariableKey key;
        key.mode = 11;
        creature.scriptVariables.ForScript_SetLocalInt(&key, 1, 1, true);
        unsigned char saved = TexManager::TextureManager::Get()->field_0xa8;
        TexManager::TextureManager::Get()->field_0xa8 = 0;
        creature.LoadAppearance(reinterpret_cast<int>(&local), 0, 0, 1);
        TexManager::TextureManager::Get()->field_0xa8 = saved;
        SetModelGoreThreshold(static_cast<AnimBaseWield *>(creature.GetAnimation()), 0.0f);
        creature.ResetFade();
        CAppearance *pa = sourceCreature->appearance;
        unsigned short cur = pa->appearanceType;
        unsigned short orig = pa->originalAppearanceType;
        if (cur == orig && static_cast<CCCreature *volatile &>(sourceCreature)->ForScript_IsHumanoid())
        {
            int animId = 0x2a5;
            if (sourceCreature->GetGender() == 2)
            {
                animId = 0x2a6;
            }
            creature.Play(animId, 0.0f, -1.0f, true);
            if (s_expressionTimeOverride != 0.0f)
            {
                creature.GetAnimation()->SetAnimationTimeById(animId, s_expressionTimeOverride);
            }
            else
            {
                creature.GetAnimation()->SetAnimationTimeById(animId,
                                                              sourceCreature->portraitProperties.Get()->expressionTime);
            }
        }
    }
}

// FUNCTION: 0x007F46E0
unsigned char PortraitRenderer::Render(char refreshClone, char placeCamera, char usePresetPortrait)
{
    if (!sourceCreature || !sourceCreature->GetAnimation() ||
        !sourceCreature->GetAnimation()->modelLods->currentModel || !sourceCreature->appearance)
        return 0;

    if (usePresetPortrait)
    {
        C2DASource *table = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(7));
        ECBase::ECString name;
        if (table)
        {
            int count = table->vf14();
            for (int row = 1; row < count; ++row)
            {
                int value;
                if (table->GetIntByRowIndex(row, 0x52bea01, &value) == true &&
                    value == GetAppearance(sourceCreature).GetAppearanceType())
                {
                    table->GetStringByRowIndex(row, 0x66b0206f, &name);
                    break;
                }
            }
        }
        if (name.size() > 0)
        {
            sourceCreature->portrait.Set(name);
            sourceCreature->portrait.NotifyObservers();
            return 1;
        }
    }

    Setup();
    if (*sourceCreature->portrait.Get() != &textureName)
    {
        sourceCreature->portrait.Set(textureName);
        sourceCreature->portrait.NotifyObservers();
    }
    if (refreshClone == 1)
    {
        RefreshClone(sourceCreature->appearance);
    }
    else
    {
        int animId = 0x2a5;
        if (sourceCreature->GetGender() == 2)
            animId = 0x2a6;
        creature.Play(animId, 0.0f, -1.0f, true);
        creature.GetAnimation()->SetAnimationTimeById(animId, sourceCreature->portraitProperties.Get()->expressionTime);
    }
    if (placeCamera == 1)
    {
        if (*GetTag(sourceCreature) == g_TagPaperdoll || *GetTag(sourceCreature) == g_TagPlayer)
        {
            CCCreature *cameraCreature = sourceCreature;
            PlaceCamera(cameraCreature->portraitProperties.Get()->f58, cameraCreature->portraitProperties.Get()->f5c,
                        cameraCreature->portraitProperties.Get()->f60, cameraCreature->portraitProperties.Get()->f68,
                        (float)(cameraCreature->portraitProperties.Get()->f64 * -1.0), 65505.0f, 65505.0f, 65505.0f);
        }
        else
        {
            PlaceCamera(65505.0f, 65505.0f, 65505.0f, 65505.0f, 65505.0f, 65505.0f, 65505.0f, 65505.0f);
        }
    }
    scene->drawOnce = 1;
    return 1;
}
