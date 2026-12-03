#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "ECBase/ECDynArray.h"

// The executable calls the vector's resize and cleanup out of line.
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);
template <> inline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}

#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "Physics/PhysicsObject.h"

template __declspec(noinline) __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

extern CRules *g_rules;

namespace Math
{
int IsWithinTolerance(float a, float b, float tolerance);
}

// the node lists' resize(n) is out of line
template __declspec(noinline) void std::vector<Graphics::IRenderableNode *>::resize(size_type newSize);

// The parameter name is the caller's temporary, built before the material is
// reached (no /GS buffer cookie).
static __forceinline void SetHeraldryTexture(const ECBase::ECString &name,
                                             ECBase::ECDynArray<Graphics::IRenderableNode *> &list, unsigned int i,
                                             const ECBase::ECString &heraldryMap)
{
    Graphics::IRenderableNode **pp;
    if (!list.RawFirst() || i >= list.InlineSize())
        pp = &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
    else
        pp = list.RawFirst() + i;
    Graphics::IRenderableNode *obj = *pp;
    static_cast<Graphics::MaterialObjectInstance *>(obj->GetMaterialInstance())->SetTextureParameter(name, heraldryMap);
}

// FUNCTION: 0x006A1290
bool AnimBaseWield::ApplyHeraldry(AnimBaseWield *wield, int slot, unsigned char heraldryId)
{
    bool result = false;
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        ECBase::ECString text;
        C2DASource *table = g_rules->gdaStore->FindTable(99);
        table->GetStringByRowId(heraldryId, 0x34312823, &text);
        result = wield->SetWeaponHeraldryMap((unsigned char)slot, text);
    }
    return result;
}

// FUNCTION: 0x00A66880
AnimBaseWield::AnimBaseWield() : AnimBase()
{
    flags = flags | 2;
    for (int i = 0; i < 2; ++i)
    {
        weaponLods[i] = new AnimModelLods(this);
        weaponAttachIndex[i] = -1;
    }
}

// FUNCTION: 0x00A66930
void AnimBaseWield::RemoveFromScene()
{
    RemoveWeaponsFromScene();
    AnimBase::RemoveFromScene();
}

// FUNCTION: 0x00A66950
void AnimBaseWield::ResetWeaponLods(unsigned char slot)
{
    if (slot >= 3 && slot <= 4)
    {
        unsigned char idx = slot - 3;
        weaponLods[idx]->Reset();
    }
}

// FUNCTION: 0x00A66980
void AnimBaseWield::SetModelVisibleFlag()
{
    AnimBase::SetModelVisibleFlag();
}

// FUNCTION: 0x00A66990
void AnimBaseWield::UpdateModelLoads()
{
    AnimBase::UpdateModelLoads();
    AnimModelLods **p = weaponLods;
    for (int i = 2; i != 0; --i)
    {
        (*p)->PollLoads();
        ++p;
    }
}

// FUNCTION: 0x00A669C0
char AnimBaseWield::LodLevelFromBand(int a, bool b)
{
    char r = AnimBase::LodLevelFromBand(a, b);
    if (r)
    {
        for (int i = 0; i < 2; ++i)
        {
            weaponLods[i]->ReloadModel(b);
        }
    }
    return r;
}

// FUNCTION: 0x00A66A00
void AnimBaseWield::ReleaseModelLod(int lod)
{
    AnimBase::ReleaseModelLod(lod);
    AnimModelLods **p = weaponLods;
    for (int i = 2; i != 0; --i)
    {
        (*p)->ReleaseModelLod(lod);
        ++p;
    }
}

// FUNCTION: 0x00A66A40
void AnimBaseWield::RequestModelLod(int lod, bool keep, bool async)
{
    AnimBase::RequestModelLod(lod, keep, async);
    AnimModelLods **p = weaponLods;
    for (int i = 2; i != 0; --i)
    {
        (*p)->RequestModelLod(lod, keep, async);
        ++p;
    }
}

// FUNCTION: 0x00A66A90
void AnimBaseWield::AddToScene(void *scene)
{
    if (scene != 0)
    {
        AnimModelLods **p = weaponLods;
        int n = 2;
        do
        {
            AnimModelLods *lod = *p;
            if (lod != 0 && lod->currentModel != 0)
            {
                Graphics::IBaseObject *model = 0;
                AnimModelLods *currentLods = *p;
                if (currentLods)
                    model = currentLods->currentModel;
                ((Graphics::ISceneInstance *)scene)->AddObject(model, true);
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::AddToScene(scene);
}

// FUNCTION: 0x00A66AF0
void AnimBaseWield::RemoveWeaponsFromScene()
{
    Graphics::ISceneInstance *scene = (Graphics::ISceneInstance *)(GetSceneInstance());
    if (scene != 0)
    {
        AnimModelLods **p = weaponLods;
        for (int i = 2; i != 0; --i)
        {
            AnimModelLods *lod = *p;
            if (lod != 0 && lod->currentModel != 0)
            {
                void *model = 0;
                AnimModelLods *&other = *p;
                if (other)
                    model = other->currentModel;
                scene->RemoveObject(model, 0);
            }
            ++p;
        }
    }
}

// FUNCTION: 0x00A66B40
Graphics::IBaseObject *AnimBaseWield::GetWeapon(int slot)
{
    if ((unsigned int)(slot - 3) <= 1)
    {
        Graphics::IBaseObject *model = 0;
        AnimModelLods *lods = weaponLods[slot - 3];
        if (lods != 0)
        {
            model = lods->currentModel;
        }
        return model;
    }
    return 0;
}

// FUNCTION: 0x00A66B70
bool AnimBaseWield::AttachWeaponToNode(unsigned int slot, unsigned int attachmentRow, unsigned short appearance,
                                       char gender, unsigned int baseItem, unsigned int weaponItem)
{
    static float s_defaultWeaponOffset = 0.019999999552965164f;
    static float s_femaleWeaponOffsetScale = 0.20000000298023224f;
    if (slot - 3U <= 1)
    {
        Graphics::IBaseObject *weapon = GetWeapon(slot);
        if (weapon != 0)
        {
            struct
            {
                float baseOffset;
                GraphicsStructures::Object *object;
                float weaponOffset;
            } attachment;
            attachment.object = static_cast<GraphicsStructures::Object *>(weapon);
            if (attachment.object != 0)
            {
                ECBase::ECString name;
                g_rules->GetString(0x5b, attachmentRow, 0x90028895, &name);
                Graphics::IBaseObject *model = modelLods->currentModel;
                if (model != 0)
                {
                    Graphics::IAnimatable *animatable = model->AsAnimatable();
                    if (animatable != 0)
                    {
                        GraphicsStructures::ObjectNode *target = animatable->FindNodeByName(&name);
                        if (target != 0)
                        {
                            float offset = 0.0f;
                            unsigned char hasOffset = 0;
                            g_rules->GetBool(0x5b, attachmentRow, 0x15a045b8, &hasOffset);
                            if (hasOffset)
                            {
                                offset = 0.0f;
                                g_rules->GetFloat(2, appearance, 0x15a045b8, &offset);
                                if (gender == 2)
                                {
                                    offset = s_femaleWeaponOffsetScale * offset;
                                }
                                attachment.baseOffset = s_defaultWeaponOffset;
                                g_rules->GetFloat(6, baseItem, 0x15a045b8, &attachment.baseOffset);
                                attachment.weaponOffset = 0.0f;
                                g_rules->GetFloat(6, weaponItem, 0x15a045b8, &attachment.weaponOffset);
                                offset = attachment.baseOffset + offset + attachment.weaponOffset;
                            }
                            Math::Vector4f translation;
                            translation.x = 0.0f;
                            translation.y = 0.0f;
                            translation.z = 0.0f;
                            translation.w = 1.0f;
                            if (!(unsigned char)Math::IsWithinTolerance(offset, 0.0f, 1e-06f))
                            {
                                struct
                                {
                                    Quaternion rotation;
                                    Quaternion inverse;
                                    __declspec(align(16)) Vector3 rotated;
                                    __declspec(align(16)) Quaternion orientation;
                                    __declspec(align(16)) Vector3 scaled;
                                    __declspec(align(16)) Vector3 axis;
                                } vectors;
                                vectors.rotation.x = 0.0f;
                                vectors.rotation.y = 0.0f;
                                vectors.rotation.z = 0.0f;
                                vectors.rotation.w = 1.0f;
                                target->UpdateAndGetWorldRotation(&vectors.rotation.x);
                                typedef Vector3 *(Quaternion::*GetYAxisRetFn)(Vector3 *);
                                Vector3 *displacement = static_cast<Vector3 *>(Vector3::Scale3(
                                    &vectors.scaled,
                                    &Quaternion::RotateVector(
                                         &vectors.rotated, vectors.rotation.Conjugate(&vectors.inverse),
                                         (static_cast<Quaternion *>(GetOrientation(&vectors.orientation))
                                              ->*reinterpret_cast<GetYAxisRetFn>(
                                                     static_cast<void (Quaternion::*)(float *)>(
                                                         &Quaternion::GetYAxis)))(&vectors.axis))
                                         ->x,
                                    offset));
                                memcpy(&translation.x, displacement, sizeof(Vector3));
                                translation.w = 1.0f;
                            }
                            attachment.object->ReleaseDependencies();
                            attachment.object->AttachToObjectNode(
                                static_cast<GraphicsStructures::Object *>(animatable), target, &name,
                                reinterpret_cast<const Math::VectorUA4f *>(&translation), 0);
                            weaponAttachIndex[slot - 3] = attachmentRow;
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00A66E70
bool AnimBaseWield::DetachWeapon(int slot)
{
    if ((unsigned int)(slot - 3) <= 1)
    {
        Graphics::IBaseObject *weapon = GetWeapon(slot);
        if (weapon != 0)
        {
            GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(weapon);
            if (object != 0)
            {
                Graphics::IBaseObject *model = modelLods->currentModel;
                if (model != 0 && model->AsAnimatable() != 0)
                {
                    object->ReleaseDependencies();
                    weaponAttachIndex[slot - 3] = -1;
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00A66ED0
void AnimBaseWield::UnloadWeapons()
{
    for (int i = 0; i < 2; ++i)
    {
        DetachWeapon(i + 3);
        weaponLods[i]->Reset();
    }
}

// FUNCTION: 0x00A66F10
void AnimBaseWield::SetModelFlags(unsigned int bits)
{
    AnimModelLods **p = weaponLods;
    int n = 2;
    do
    {
        if (*p != 0)
        {
            Graphics::IBaseObject *m = (*p)->currentModel;
            if (m != 0)
            {
                m->SetFlagBits(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::SetModelFlags(bits);
}

// FUNCTION: 0x00A66F60
void AnimBaseWield::ClearModelFlags(unsigned int bits)
{
    AnimModelLods **p = weaponLods;
    int n = 2;
    do
    {
        AnimModelLods *l = *p;
        if (l != 0)
        {
            Graphics::IBaseObject *m = l->currentModel;
            if (m != 0)
            {
                m->ClearFlagBits(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::ClearModelFlags(bits);
}

// FUNCTION: 0x00A66FB0
bool AnimBaseWield::SetOpacity(float alpha, bool flag)
{
    for (int i = 0; i < 2; ++i)
    {
        if (weaponLods[i] != 0 && weaponLods[i]->currentModel != 0)
        {
            ApplyModelOpacity(weaponLods[i]->currentModel, alpha, flag);
        }
    }
    return AnimBase::SetOpacity(alpha, flag);
}

// FUNCTION: 0x00A67010
void AnimBaseWield::SetTintColor(const Vector3 *color, bool skipCompare)
{
    if (skipCompare || Vector3::NotEquals(color, &tintColor))
    {
        AnimModelLods **p = weaponLods;
        int n = 2;
        do
        {
            if (*p != 0)
            {
                Graphics::IBaseObject *model = (*p)->currentModel;
                if (model != 0)
                {
                    model->SetTintColor((void *)color);
                }
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetTintColor(color, false);
}

// FUNCTION: 0x00A67080
void AnimBaseWield::SetColorAlpha(float a)
{
    AnimModelLods **p = weaponLods;
    int i = 2;
    do
    {
        if (*p != 0)
        {
            Graphics::IBaseObject *m = (*p)->currentModel;
            if (m != 0)
            {
                m->SetTintAlpha(&a);
            }
        }
        ++p;
        --i;
    } while (i != 0);
    AnimBase::SetColorAlpha(a);
}

// FUNCTION: 0x00A670D0
void AnimBaseWield::SetColor(void *colour)
{
    if (Math::VectorUA4f::NotEquals4(static_cast<float *>(colour), &color.x))
    {
        AnimModelLods **p = weaponLods;
        int n = 2;
        do
        {
            AnimModelLods *lods = *p;
            if (lods != 0)
            {
                Graphics::IBaseObject *m = lods->currentModel;
                if (m != 0)
                {
                    reinterpret_cast<void(__thiscall *)(Graphics::IBaseObject *, const void *)>(
                        (*reinterpret_cast<void ***>(m))[70])(m, colour);
                }
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetColor(colour);
}

// FUNCTION: 0x00A67130
unsigned int AnimBaseWield::GetModelStateBits()
{
    unsigned int bits = AnimBase::GetModelStateBits();
    AnimModelLods **p = weaponLods;
    for (int i = 2; i != 0; --i)
    {
        AnimModelLods *lods = *p;
        if (lods != 0)
        {
            Graphics::IBaseObject *model = lods->currentModel;
            if (model != 0)
            {
                Physics::PhysicsObject *physics = static_cast<GraphicsStructures::Object *>(model)->physicsObject;
                if (physics != 0)
                {
                    bits |= physics->GetCombinedGroupsMask();
                }
            }
        }
        ++p;
    }
    return bits;
}

// FUNCTION: 0x00A67180
bool AnimBaseWield::SetFlaggedMeshValue(int v)
{
    bool result = true;
    AnimModelLods **p = weaponLods;
    int n = 2;
    do
    {
        if (*p != 0 && (*p)->currentModel != 0)
        {
            bool ok = AnimBase::SetMeshes28((*p)->currentModel, v);
            result = result & ok;
        }
        ++p;
        --n;
    } while (n != 0);
    bool r = AnimBase::SetFlaggedMeshValue(v);
    r &= result;
    return r;
}

// FUNCTION: 0x00A671D0
void AnimBaseWield::ForwardModel37(unsigned arg)
{
    AnimModelLods **p = weaponLods;
    int i = 2;
    do
    {
        if (*p != 0)
        {
            Graphics::IBaseObject *model = (*p)->currentModel;
            if (model != 0)
            {
                AnimBase::CallModelSlot37(model, arg);
            }
        }
        ++p;
    } while (--i != 0);
    AnimBase::ForwardModel37(arg);
}

// FUNCTION: 0x00A67220
void AnimBaseWield::Unload()
{
    UnloadWeapons();
    AnimBase::Unload();
}

// FUNCTION: 0x00A67230
AnimBaseWield::~AnimBaseWield()
{
    Unload();
    for (int i = 0; i < 2; ++i)
    {
        AnimModelLods *p = weaponLods[i];
        if (p)
        {
            delete p;
        }
    }
}

// FUNCTION: 0x00A672F0
bool AnimBaseWield::LoadWeapon(void *name, int slot, void *a, void *b, void *c)
{
    bool loaded;
    unsigned char idx = (unsigned char)(slot - 3);
    if (idx <= 1)
    {
        unsigned int i;
        {
            loaded = weaponLods[idx]->LoadModel(name, L"weapon", (int)a, (int)b, (int)c, 0);
        }
        weaponAttachIndex[idx] = -1;
        if (loaded)
        {
            AddModelToScene(weaponLods[idx]->currentModel);
            static ECBase::ECDynArray<Graphics::IRenderableNode *> s_meshList(0);
            s_meshList.resize(0);
            AnimModelLods *lod = weaponLods[idx];
            Graphics::IBaseObject *weapon = lod->currentModel;
            weapon->GetNodesOfKind(1, &s_meshList);

            int count = s_meshList.InlineSize();
            for (i = 0; (int)i < count; ++i)
            {
                Graphics::IRenderableNode **p;
                if (s_meshList.RawFirst() != 0)
                {
                    if (i < s_meshList.InlineSize())
                        p = s_meshList.RawFirst() + i;
                    else
                        p = &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
                }
                else
                    p = &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
                Graphics::IRenderableNode *obj = *p;
                Graphics::MaterialObjectInstance *mo =
                    static_cast<Graphics::MaterialObjectInstance *>(obj->GetMaterialInstance());
                if (mo != 0)
                {
                    mo->SetTextureParameter(L"mml_tGoreMap", "Gore_Default");
                }
            }
            weaponLods[idx]->currentModel->SetTintColor(&tintColor);
        }
    }
    else
    {
        loaded = false;
    }
    return loaded;
}

// FUNCTION: 0x00A67510
bool AnimBaseWield::ApplyWeaponTint(void *tint, unsigned char slot)
{
    if ((unsigned char)(slot - 3) <= 1)
    {
        Graphics::IBaseObject *weapon = GetWeapon((int)slot);
        if (weapon != 0)
        {
            ECBase::ECDynArray<Graphics::IRenderableNode *> list(0);
            weapon->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < list.InlineSize(); ++i)
            {
                Graphics::IRenderableNode **p = i < list.InlineSize()
                                                    ? &list.CheckedAt(i)
                                                    : &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
                SetTintMaskColors(*p, tint);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00A675D0
bool AnimBaseWield::SetWeaponHeraldryMap(unsigned char slot, const ECBase::ECString &heraldryMap)
{
    if ((unsigned char)(slot - 3) <= 1 && !heraldryMap.empty())
    {
        if (GetWeapon(slot) != 0)
        {
            ECBase::ECDynArray<Graphics::IRenderableNode *> list(0);
            Graphics::IBaseObject *w = GetWeapon(slot);
            w->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < list.InlineSize(); i++)
            {
                SetHeraldryTexture(L"mml_tHeraldryMap", list, i, heraldryMap);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00A676F0
void AnimBaseWield::SetWeaponTrailsEnabled(bool enabled)
{
    int slot = 3;
    do
    {
        Graphics::IBaseObject *w = GetWeapon(slot);
        if (w != 0)
        {
            GraphicsStructures::Object *weapon =
                reinterpret_cast<GraphicsStructures::Object *>(reinterpret_cast<char *>(w) - 8);
            if (weapon != 0)
            {
                static ECBase::ECDynArray<Graphics::IRenderableNode *> s_nodeList(0);
                s_nodeList.resize(0);
                Graphics::IBaseObject *host =
                    reinterpret_cast<Graphics::IBaseObject *>(reinterpret_cast<char *>(weapon) + 8);
                host->GetNodesOfKind(0x15, &s_nodeList);
                for (unsigned j = 0; j < s_nodeList.size(); ++j)
                {
                    Graphics::IRenderableNode *elem = s_nodeList[j];
                    GraphicsStructures::ObjectNodeWeapontrail *n =
                        static_cast<GraphicsStructures::ObjectNodeWeapontrail *>(elem);
                    if (n->enabled != enabled)
                    {
                        n->curved = true;
                        n->enabled = enabled;
                        n->resetPending = enabled;
                        bool disabled = !enabled;
                        n->fading = disabled;
                        if (disabled)
                        {
                            n->fadeProgress = 0.0f;
                        }
                    }
                }
            }
        }
        ++slot;
    } while (slot < 5);
}

// FUNCTION: 0x00AD94C0 `AnimBaseWield::LoadWeapon'::`9'::`dynamic atexit destructor for 's_meshList''

// FUNCTION: 0x00AD94D0 `AnimBaseWield::SetWeaponTrailsEnabled'::`10'::`dynamic atexit destructor for 's_nodeList''

// Globals the exe builds at start-up: named by address, no code of ours reads them yet. Where a line says so, the unit
// is not proven. reads them yet.
ECBase::ECString DAT_00c4be0c(L"paperdoll");        // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4be28(L"player");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4be4c(L"");                 // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c2b8(L"FaceM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c2d4(L"EyesM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c2f0(L"HairM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c30c(L"BeardM1");          // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c328(L"NeckM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c344(L"LashesM1");         // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c368(L"<chest>");          // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c384(L"GlovesM1");         // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c3a0(L"BootsM1");          // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c3bc(L"<main_weapon>");    // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c3d8(L"<offhand_weapon>"); // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c3f4(L"HelmetM1");         // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c410(L"CloakM1");          // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c488(L"FaceM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c4a4(L"EyesM1");           // unit not proven: placed by tu_map object range
ECBase::ECString DAT_00c4c4c0(L"HairM1");           // unit not proven: placed by tu_map object range