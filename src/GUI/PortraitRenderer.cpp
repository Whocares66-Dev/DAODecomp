// The original translation unit of the object 0x007F3120..0x007F4A50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Graphics/Format.h"
#include "PortraitRenderer.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "ECFileAccess/Aliases.h"
#include "GraphicsStructures/SceneCamera.h"
#include "Renderer/ClearColor.h"
#include "Renderer/Renderer.h"
#include "SaveGame.h"
#include "TexManager/TextureManager.h"
#include <dao_x87.h>
#include "Game/ScriptConstants.h"

ECBase::ECString g_TagPaperdoll(L"paperdoll");

ECBase::ECString g_TagPlayer(L"player");

extern CRules *g_rules;

static const int kPortraitTable = 7;

namespace PortraitColumn
{
const unsigned int AppearanceType = 0x052bea01;
const unsigned int Pitch = 0x5b84aec7;
const unsigned int Facing = 0x97a92b07;
const unsigned int Distance = 0xefbefd6c;
const unsigned int VerticalOffset = 0xdb253899;
const unsigned int HorizontalOffset = 0x3a4bfc34;
const unsigned int LightX = 0x8327ea19;
const unsigned int LightY = 0x1e280b6f;
const unsigned int LightZ = 0x62492eb4;
const unsigned int Tag = 0x88578372;
const unsigned int Tint = 0xc9210008;
const unsigned int ExpressionTime = 0x39950924;
const unsigned int PresetName = 0x66b0206f;
} // namespace PortraitColumn

bool SetModelGoreThreshold(AnimBase *model, float goreLevel);

// Render passes this float for each setting that PlaceCamera should read from the portrait table.
static const float s_unsetCameraValue = 65505.0f;

static inline const ECBase::ECString &GetTag(const CCCreature *c)
{
    return c->tagText;
}

static inline const wchar_t *CharacterFolder(const CClientExoApp *app)
{
    const SaveGame &save = *app->saveGame;
    return save.characterFolderName.c_str();
}

// FUNCTION: 0x007F3120
void PortraitRenderer::UpdateGraphicsObject()
{
    if (renderer != 0)
        renderer->SaveQueuedScreenshots();
}

static inline Vector3f Scaled(const Math::Vector4f &v, float scale)
{
    return Vector3f(v.x * scale, v.y * scale, v.z * scale);
}

static inline Vector3f Cartesian(const Math::Vector4f &point)
{
    const float inverseW = point.w != 0.0f ? 1.0f / point.w : 1.0f;
    return Scaled(point, inverseW);
}

// FUNCTION: 0x007F3130
void PortraitRenderer::PlaceCamera(float pitch, float facing, float distance, float verticalOffset,
                                   float horizontalOffset, float lightX, float lightY, float lightZ)
{
    static float s_cameraDistanceBias;
    static float s_fovDegrees = 10.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(kPortraitTable);
    if (table)
    {
        int row = cameraRow;
        bool changed = false;
        if (GetTag(sourceCreature) != &g_TagPaperdoll)
        {
            CCCreature *source = sourceCreature;
            CAppearance *appearance = source->appearance;
            changed = appearance->appearanceType != appearance->originalAppearanceType;
            changed |= cameraRow == 1 && sourceCreature->appearance->appearanceType != 15 &&
                       GetTag(sourceCreature) != &g_TagPlayer;
            if (changed)
            {
                int count = table->GetRowCount();
                for (int i = 1; i < count; ++i)
                {
                    int type;
                    if (table->GetIntByRowIndex(i, PortraitColumn::AppearanceType, &type) == true &&
                        type == sourceCreature->appearance->appearanceType)
                    {
                        row = i;
                        break;
                    }
                }
            }
        }

        if (pitch == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::Pitch, &pitch);
        if (facing == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::Facing, &facing);
        if (distance == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::Distance, &distance);
        if (verticalOffset == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::VerticalOffset, &verticalOffset);
        if (horizontalOffset == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::HorizontalOffset, &horizontalOffset);
        if (lightX == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::LightX, &lightX);
        if (lightY == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::LightY, &lightY);
        if (lightZ == s_unsetCameraValue || changed)
            table->GetFloatByRowIndex(row, PortraitColumn::LightZ, &lightZ);
    }

    {
        float sine, cosine;
        Vector3f position;
        position.y += (s_cameraDistanceBias + distance) * 30.0 / s_fovDegrees;
        {
            Vector3f rotated(Vector3f::Uninitialized);
            position = *Quaternion::RotateVector(&rotated, &Quaternion::FromYawPitchRoll(0.0f, pitch, 0.0f), &position);
        }
        Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(Vector3f(-position.x, -position.y, -position.z)),
                                                    -pitch, 0.0f);
        {
            Math::Vector4f axis, unit;
            position = Scaled(*Vector3::Normalized(&unit, q.GetXAxis(&axis)), horizontalOffset) + position;
        }
        {
            Math::Vector4f axis, unit;
            position = Scaled(*Vector3::Normalized(&unit, q.GetZAxis(&axis)), verticalOffset) + position;
        }
        {
            Quaternion product;
            q = *Quaternion::Multiply(&product, q, Quaternion::FromYawPitchRoll(0.0f, 90.0f, 0.0f));
        }
        {
            Quaternion conjugate;
            q = *q.Conjugate(&conjugate);
        }

        Math::Vector4f head(0.0f, 0.0f, 0.0f, 1.0f);
        float angle = -facing * 0.017453279346227646;
        DAO_SinCos(angle, &sine, &cosine);
        Math::Vector4f orientation(sine, cosine, 0.0f);
        creature.SetOrientation(&orientation);
        creature.HeadTransform(&head.x);
        position = Cartesian(head) + position;

        Math::Vector4f light1 = lightRig->GetPlace();
        Math::Vector4f light2 = lightProbe->GetPlace();
        light1.x = lightX;
        light2.x = lightX;
        light1.y = lightY;
        light2.y = lightY;
        light1.z = lightZ;
        light2.z = lightZ;
        lightRig->SetPlace(&light1);
        lightProbe->SetPlace(&light2);

        if (camera)
        {
            float fov = s_fovDegrees * 0.017453279346227646;
            camera->SetPositionOrientation(&position.x, &q.x);
            camera->SetFieldOfView(fov);
            camera->SetNearFar(0.15f, 40.0f);
            if (renderer)
            {
                Graphics::RenderTarget *target = renderer->GetRenderTarget();
                if (target)
                    camera->SetViewport(0, 0, target->GetWidth(), target->GetHeight());
            }
        }
    }
}

// FUNCTION: 0x007F3740
void PortraitRenderer::ReadPortraitRow()
{
    int tint = 1;
    float expressionTime = 0.0f;
    if (GetTag(sourceCreature) != &g_TagPlayer)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(kPortraitTable);
        if (table != 0)
        {
            ECBase::ECString rowTag;
            const int count = table->GetRowCount();
            for (int row = 1; row < count; ++row)
            {
                if (table->GetStringByRowIndex(row, PortraitColumn::Tag, &rowTag) != 1)
                    continue;
                const ECBase::ECString &sourceTag = GetTag(sourceCreature);
                if (rowTag.ToLowerAscii() == sourceTag.ToLowerAscii())
                {
                    cameraRow = row;
                    break;
                }
            }
            table->GetIntByRowIndex(cameraRow, PortraitColumn::Tint, &tint);
            table->GetFloatByRowIndex(cameraRow, PortraitColumn::ExpressionTime, &expressionTime);
        }
    }
    sourceCreature->portraitProperties.Get()->portraitTint.Set(tint);
    sourceCreature->portraitProperties.Get()->expressionTime = expressionTime;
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
            ECBase::ECString::Format(&result, L"%ls%ls\\%ls", FindAlias(L"PLAYERS").c_str(), CharacterFolder(app),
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
PortraitRenderer::PortraitRenderer(CCCreature *owner)
    : targetTexture(0), viewport(0), camera(0), lightRig(0), lightProbe(0), scene(0), renderer(0), creature(-1, 0, 1),
      sourceCreature(owner), setUp(0), cameraRow(1)
{
    ReadPortraitRow();
}

static inline void SetPortraitAppearanceType(CCCreature &creature, CCCreature *sourceCreature)
{
    const CAppearance &appearance = *sourceCreature->appearance;
    const unsigned short appearanceType = appearance.GetAppearanceType();
    creature.movementController.SetAppearanceType(appearanceType, sourceCreature->GetGender());
}

const wchar_t *PortraitRenderer::s_namePrefix = L"portrait_";

// FUNCTION: 0x007F3E20
void PortraitRenderer::Setup()
{
    if (setUp)
        return;
    setUp = 1;
    viewport = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->CreateViewport();
    viewport->Set(0, 0, 146, 146, 0.0f, 1.0f);
    camera = new GraphicsStructures::SceneCamera(L"SceneCamera", false, 0);
    scene = g_graphics->CreateScene();

    static unsigned s_counter;
    const unsigned long number = s_counter++;
    textureName = (s_namePrefix + GetTag(sourceCreature)) + number;
    targetTexture = TexManager::TextureManager::Get()->CreateRenderTarget(textureName, 146, 146, 1,
                                                                          Graphics::FormatA8R8G8B8, 1, 0, 0);
    sourceCreature->portrait.Set(textureName);
    SetPortraitAppearanceType(creature, sourceCreature);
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
        renderer = Renderer::Renderer::CreateForTexture(Graphics::GetDirectDriver(), targetTexture);
        renderer->sceneRenderingEnabled = false;
        {
            Renderer::ClearColor color = {0.0f, 0.0f, 0.0f, 0.0f};
            renderer->SetClearColor(color);
        }
        scene->offscreenTarget = renderer;
        scene->drawEnabled = false;
        scene->forceSeparateAlphaBlend = true;
        graphics->AddOffscreenScene(scene);
    }
}

// FUNCTION: 0x007F41D0 CAppearance::CAppearance(const CAppearance &)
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
        CAppearance local(*appearance);
        local.SetSlotBaseItem(5, 0xffff);
        local.SetSlotVariation(5, 0xff);
        local.SetSlotBaseItem(3, 0xffff);
        local.SetSlotVariation(3, 0xff);
        local.SetSlotBaseItem(4, 0xffff);
        local.SetSlotVariation(4, 0xff);
        SetPortraitAppearanceType(creature, sourceCreature);
        creature.CreateAnimBase(8);
        creature.SetUnavailableLevels(0xe);
        creature.SetModelLodLevel(0);
        ScriptVariableKey key;
        key.mode = 11;
        creature.scriptVariables.ForScript_SetLocalInt(&key, 1, 1, true);
        unsigned char saved = TexManager::TextureManager::Get()->asyncLoadsAllowed;
        TexManager::TextureManager::Get()->asyncLoadsAllowed = 0;
        creature.LoadAppearance(&local, 0, 0, 1);
        TexManager::TextureManager::Get()->asyncLoadsAllowed = saved;
        SetModelGoreThreshold(creature.GetAnimation(), 0.0f);
        creature.ResetFade();
        if (sourceCreature->appearance->GetAppearanceType() ==
                sourceCreature->appearance->GetOriginalAppearanceType() &&
            sourceCreature->ForScript_IsHumanoid())
        {
            int animId = 0x2a5;
            if (sourceCreature->GetGender() == ScriptConst::GENDER_FEMALE)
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
        C2DASource *table = g_rules->gdaStore->FindTable(kPortraitTable);
        ECBase::ECString name;
        if (table)
        {
            int count = table->GetRowCount();
            for (int row = 1; row < count; ++row)
            {
                int value;
                if (table->GetIntByRowIndex(row, PortraitColumn::AppearanceType, &value) != true)
                    continue;
                const CAppearance &appearance = *sourceCreature->appearance;
                if (value == appearance.GetAppearanceType())
                {
                    table->GetStringByRowIndex(row, PortraitColumn::PresetName, &name);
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
        if (sourceCreature->GetGender() == ScriptConst::GENDER_FEMALE)
            animId = 0x2a6;
        creature.Play(animId, 0.0f, -1.0f, true);
        creature.GetAnimation()->SetAnimationTimeById(animId, sourceCreature->portraitProperties.Get()->expressionTime);
    }
    if (placeCamera == 1)
    {
        if (GetTag(sourceCreature) == g_TagPaperdoll || GetTag(sourceCreature) == g_TagPlayer)
        {
            CCCreature *cameraCreature = sourceCreature;
            PlaceCamera(cameraCreature->portraitProperties.Get()->pitch, cameraCreature->portraitProperties.Get()->yaw,
                        cameraCreature->portraitProperties.Get()->distance,
                        cameraCreature->portraitProperties.Get()->verticalOffset,
                        cameraCreature->portraitProperties.Get()->horizontalOffset * -1.0, s_unsetCameraValue,
                        s_unsetCameraValue, s_unsetCameraValue);
        }
        else
        {
            PlaceCamera(s_unsetCameraValue, s_unsetCameraValue, s_unsetCameraValue, s_unsetCameraValue,
                        s_unsetCameraValue, s_unsetCameraValue, s_unsetCameraValue, s_unsetCameraValue);
        }
    }
    scene->drawOnce = 1;
    return 1;
}
