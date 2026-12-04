// The original translation unit of the object 0x007F3120..0x007F4A50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
#include "Quaternion.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/RenderTarget.h"
#include <dao_x87.h>

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

ECBase::ECString g_TagPaperdoll(L"paperdoll");

ECBase::ECString g_TagPlayer(L"player");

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

#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/Morph.h"
#include "TintBlock.h"

template <> GraphicsStructures::Morph *Multithreading::SynchSafePointer<GraphicsStructures::Morph>::Get();

#include "CResGFF.h"
#include "Gff4/BlockRef.h"
#include "CExoGFF.h"
#include "CCItem.h"
#include "CClientOptions.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "TintFile.h"
#include <math.h>
#include <string.h>
#include "CCCreature.h"

static __forceinline void *TemplateResourceAddress(const CResRef &resource)
{
    return const_cast<CResRef *>(&resource);
}

extern CClientOptions *g_ClientOptions;

namespace GraphicsStructures
{
Multithreading::SynchSafePointer<Morph> CreateWithRenderDevice(ECBase::ECString *name);

}

template __declspec(noinline) void std::vector<ECBase::ECString>::resize(size_type count);

template __declspec(noinline) void std::vector<TintBlock>::push_back(const TintBlock &value);

Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *model, unsigned char part);

static __forceinline void SetNodeHidden(Graphics::IRenderableNode *node, bool hidden)
{
    unsigned int oldFlags = node->flags;
    if (hidden)
        node->flags |= 0x400;
    else
        node->flags &= ~0x400;
    if (node->flags != oldFlags)
        node->SyncUmbraProperties(oldFlags);
}

static __forceinline void SetMorphNamed(CAppearance *appearance, const ECBase::ECString &name)
{
    appearance->SetMorphName(&name);
}

#include "ECBase/ECHashParams.h"
#include "TwoDimArrayCache.h"
#include "dao_vc8_intrin.h"

typedef TwoDimArrayCache::Entry *EntryPtr;

typedef stdext::_Hash<stdext::_Hmap_traits<int, EntryPtr, ECBase::ECHashParams<int>,
                                           std::allocator<std::pair<const int, EntryPtr> >, false> >
    EntryHash;

// The exe calls these list and hash members out of line.

namespace std
{
template __declspec(noinline) list<EntryPtr>::size_type list<EntryPtr>::size()
    const; // 0x007B51E0 (folded: Stub::GetDword_0x8)

template __declspec(noinline) EntryPtr &list<EntryPtr>::front(); // 0x00697BF0

template __declspec(noinline) void list<EntryPtr>::push_back(const EntryPtr &value); // 0x00698C30

} // namespace std

extern "C" void _ReadWriteBarrier(void);

#pragma intrinsic(_ReadWriteBarrier)

static __forceinline int ReadAppearanceInt(CResGFF *gff, unsigned int *handle, char *name, int *success,
                                           unsigned int value)
{
    return gff->ReadFieldINT(handle, name, success, value);
}

template <class T> static __forceinline T Snapshot(const T &field)
{
    T value = field;
    _ReadWriteBarrier();
    return value;
}

static __forceinline void SetEmptyHeraldry(AnimBase *sink, const ECBase::ECString &name)
{
    sink->SetHeraldryMap(0, const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x007F3120
void PortraitRenderer::UpdateGraphicsObject()
{
    if (renderer != 0)
        renderer->SaveQueuedScreenshots();
}

static __forceinline Vector3f Scaled(const Vector3 &v, float scale)
{
    return Vector3f(v.x * scale, v.y * scale, scale * v.z);
}

static __forceinline Vector3f Cartesian(const Math::Vector4f &point)
{
    float inverseW = point.w != 0.0f ? 1.0f / point.w : 1.0f;
    return Vector3f(inverseW * point.x, point.y * inverseW, inverseW * point.z);
}

// FUNCTION: 0x007F3130
void PortraitRenderer::PlaceCamera(float pitch, float facing, float distance, float verticalOffset,
                                   float horizontalOffset, float lightX, float lightY, float lightZ)
{
    static float s_cameraDistanceBias;
    static float s_fovDegrees = 10.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(7);
    if (table)
    {
        int row = cameraRow;
        bool changed = false;
        ECBase::ECString *tag = &sourceCreature->tagText;
        if (*tag != &g_TagPaperdoll)
        {
            CCCreature *source = sourceCreature;
            CAppearance *appearance = source->appearance;
            changed = appearance->appearanceType != appearance->originalAppearanceType;
            changed |= cameraRow == 1 && sourceCreature->appearance->appearanceType != 15 &&
                       *GetTag(sourceCreature) != &g_TagPlayer;
            if (changed)
            {
                int count = table->vf14();
                for (int i = 1; i < count; ++i)
                {
                    int type;
                    if (table->GetIntByRowIndex(i, 0x052bea01, &type) == true &&
                        type == sourceCreature->appearance->appearanceType)
                    {
                        row = i;
                        break;
                    }
                }
            }
        }

        if (pitch == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x5b84aec7, &pitch);
        if (facing == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x97a92b07, &facing);
        if (distance == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0xefbefd6c, &distance);
        if (verticalOffset == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0xdb253899, &verticalOffset);
        if (horizontalOffset == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x3a4bfc34, &horizontalOffset);
        if (lightX == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x8327ea19, &lightX);
        if (lightY == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x1e280b6f, &lightY);
        if (lightZ == 65505.0 || changed)
            table->GetFloatByRowIndex(row, 0x62492eb4, &lightZ);
    }

    {
        float sine, cosine;
        Vector3f position;
        position.x = 0.0;
        position.z = 0.0;
        position.y = static_cast<float>((s_cameraDistanceBias + distance) * 30.0 / s_fovDegrees + 0.0);
        {
            AxisVector3 rotated;
            position.simd = _mm_load_ps(&Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotated),
                                                                  &Quaternion::FromYawPitchRoll(0.0f, pitch, 0.0f),
                                                                  reinterpret_cast<Vector3 *>(&position))
                                             ->x);
        }
        Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(
                                                        &Math::Vector4f(-position.x, -position.y, -position.z))),
                                                    -pitch, 0.0f);
        {
            AxisVector3 axis, unit;
            position = Scaled(*Vector3::Normalized(reinterpret_cast<Vector3 *>(&unit),
                                                   q.GetXAxis(reinterpret_cast<Vector3 *>(&axis))),
                              horizontalOffset) +
                       position;
        }
        {
            AxisVector3 axis, unit;
            position = Scaled(*Vector3::Normalized(reinterpret_cast<Vector3 *>(&unit),
                                                   q.GetZAxis(reinterpret_cast<Vector3 *>(&axis))),
                              verticalOffset) +
                       position;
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
        float angle = static_cast<float>(-facing * 0.017453279346227646);
        DAO_SinCos(angle, &sine, &cosine);
        Vector3f orientation(sine, cosine, 0.0f);
        creature.SetOrientation(&orientation.simd);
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
            float fov = static_cast<float>(s_fovDegrees * 0.017453279346227646);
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
    int ival = 1;
    float fval = 0.0f;
    int i = ival;
    ECBase::ECString *tag = GetTag(sourceCreature);
    if (*tag != &g_TagPlayer)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(7);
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
        scene->forceSeparateAlphaBlend = true;
        graphics->AddOffscreenScene(scene);
    }
}

static __forceinline void CopyPartState(CAppearance &dst, const CAppearance &src)
{
    memcpy(dst.slotBaseItem, src.slotBaseItem, sizeof(dst.slotBaseItem));
    memcpy(dst.slotVariation, src.slotVariation, sizeof(dst.slotVariation));
    memcpy(dst.slotHeraldry, src.slotHeraldry, sizeof(dst.slotHeraldry));
    memcpy(dst.slotMaterialType, src.slotMaterialType, sizeof(dst.slotMaterialType));
    memcpy(dst.slotTintOverride, src.slotTintOverride, sizeof(dst.slotTintOverride));
    memcpy(dst.gore, src.gore, sizeof(dst.gore));
    memcpy(dst.headPartId, src.headPartId, sizeof(dst.headPartId));
    memcpy(dst.headPartVariation, src.headPartVariation, sizeof(dst.headPartVariation));
    memcpy(dst.headPartGore, src.headPartGore, sizeof(dst.headPartGore));
}

// FUNCTION: 0x007F41D0
CAppearance::CAppearance(const CAppearance &src)
    : bodyTintMask(src.bodyTintMask), originalBodyTintMask(src.originalBodyTintMask), tattoo(src.tattoo),
      skinTint(src.skinTint), bodyTint(src.bodyTint), originalBodyTint(src.originalBodyTint),
      tattooTint(src.tattooTint), hairColor(src.hairColor), eyesColor(src.eyesColor), f40(src.f40), f44(src.f44),
      f48(src.f48), gender(src.gender), dw54(src.dw54), appearanceType(src.appearanceType),
      originalAppearanceType(src.originalAppearanceType), loaded(src.loaded), decapitated(src.decapitated),
      helmetFullFace(src.helmetFullFace), radius(src.radius), height(src.height), sizeExtent(src.sizeExtent),
      tintBlock(src.tintBlock), field0x128(src.field0x128),
      headMorphName((CopyPartState(*this, src), src.headMorphName)), morphRef(src.morphRef)
{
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
        C2DASource *table = g_rules->gdaStore->FindTable(7);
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
