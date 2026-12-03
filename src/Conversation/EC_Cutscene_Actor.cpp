#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/ActionAnimateFace.h"
#include "EC/Cutscene/Actor/ActionAutoAdjustHeight.h"
#include "EC/Cutscene/Actor/ActionCameraFOV.h"
#include "EC/Cutscene/Actor/ActionChangeVisibility.h"
#include "EC/Cutscene/Actor/ActionDrawWeapon.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "EC/Cutscene/Actor/ActionJumpToCamera.h"
#include "EC/Cutscene/Actor/ActionJumpToPlace.h"
#include "EC/Cutscene/Actor/ActionLightColor.h"
#include "EC/Cutscene/Actor/ActionLightIntensity.h"
#include "EC/Cutscene/Actor/ActionLightRadius.h"
#include "EC/Cutscene/Actor/ActionLinkToActor.h"
#include "EC/Cutscene/Actor/ActionMakeActiveCamera.h"
#include "EC/Cutscene/Actor/ActionMoveSpline.h"
#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "EC/Cutscene/Actor/ActionPlayMovie.h"
#include "EC/Cutscene/Actor/ActionRotate.h"
#include "EC/Cutscene/Actor/ActionSetFog.h"
#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "EC/Cutscene/Actor/ActionShake.h"
#include "EC/Cutscene/Actor/ActionSkipMarker.h"
#include "EC/Cutscene/Actor/ActionSnapToWalkmesh.h"
#include "EC/Cutscene/Actor/ActionSound.h"
#include "EC/Cutscene/Actor/ActionSpeakLine.h"
#include "EC/Cutscene/Actor/ActionTogglePhysics.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CRoom.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "AnimWeightRequests.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Physics/IPhysicsScene.h"
#include "Pathfinding/World.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/VectorUA4f.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Conversation.h"
#include "LookAt.h"
#include "Stage.h"
#include "CRules.h"
#include "CAppearance.h"
#include "CutscenePlayer.h"
#include "SoundEmitter.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>
#include <list>
#include <map>
#include <vector>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;
extern Eclipse::IGraphicsInternal *g_graphics;
extern CRules *g_rules;
extern const double DAT_00ADE210;
extern Math::CollisionOutputParameter g_collisionOutputParameter;

class AnimBaseWield;
bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);
bool BuildAppearanceModel(CAppearance *appearance, AnimBase *entity, bool mode, unsigned id);

template <>
inline __declspec(noinline) std::vector<Math::CollisionOutputParameter>::size_type std::vector<
    Math::CollisionOutputParameter>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}

#include "Core/Vector.h"

template __declspec(noinline) std::vector<unsigned int>::vector(std::vector<unsigned int>::size_type);
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template __declspec(noinline) void std::vector<EC::Cutscene::Actor::Action *>::_Tidy() throw();
template __declspec(noinline) std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::~ECDynArray()
{
}
template __declspec(noinline) void std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::~ECDynArray()
{
}

namespace
{
__declspec(align(16)) struct RealignPose
{
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

static __forceinline float GetClipLength(const ECBase::ECString &clip)
{
    return Animation::AnimationManager::Get()->GetAnimationLength(clip);
}

static __forceinline float RoundFloat(volatile float x)
{
    return x;
}

static __forceinline Math::Vector4f *CallGetPosition(EC::Cutscene::Actor *a, Math::Vector4f *out)
{
    typedef Math::Vector4f *(EC::Cutscene::Actor::*GetPosOut)(Math::Vector4f *);
    return (a->*reinterpret_cast<GetPosOut>(&EC::Cutscene::Actor::GetPosition))(out);
}

static __forceinline Math::CollisionOutputParameter *ElemAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &v,
                                                            unsigned int i)
{
    if (i < v.InlineSize())
        return &v.CheckedAt(i);
    return &g_collisionOutputParameter;
}

static __forceinline float MaxHeight(float a, float b)
{
    if (b > a)
        return b;
    return a;
}

static __forceinline void RaycastDown(Physics::IPhysicsScene *scene,
                                      ECBase::ECDynArray<Math::CollisionOutputParameter> *hits,
                                      const Math::Vector4f *from, const Math::Vector4f &dir, unsigned int mask,
                                      int zero)
{
    scene->RaycastAllRay(hits, &from->x, &dir.x, mask, zero);
}

static __forceinline unsigned char GetFlagByte(const Math::CollisionOutputParameter *e)
{
    unsigned int f = *(const unsigned int *)(const float *)&e->collisionMask;
    return (unsigned char)(f >> 24);
}

static __forceinline EC::Cutscene::Actor::ClipRecord *ClipAt(ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord> &arr,
                                                             unsigned int i)
{
    if (i < arr.InlineSize())
        return &((EC::Cutscene::Actor::ClipRecord *volatile &)arr.RawFirstRef())[i];
    return &ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default;
}

static __forceinline unsigned int &CrustAt(const std::vector<unsigned int> &values, unsigned int i)
{
    const ECBase::ECDynArray<unsigned int> *arr = reinterpret_cast<const ECBase::ECDynArray<unsigned int> *>(&values);
    unsigned int *p = arr->RawFirst();
    if (p)
    {
        unsigned int count = (unsigned int)(arr->RawLast() - p);
        p += i;
        if (i < count)
            return *p;
    }
    return *(unsigned int *)&ECBase::ECDynArray<int>::s_default;
}

static __forceinline int GetActorIdOf(const EC::Cutscene::Actor *a)
{
    return a->actorId;
}

static __forceinline bool IsPartyLeader(CCObject *object)
{
    CCParty *party = g_clientExoApp->GetParty();
    unsigned leader = party->leader.Get();
    return leader == object->CGameObject_data.Get();
}

static __forceinline void SetModelPlaceImpl(Math::Vector4f *arg, EC::Cutscene::Actor *self, unsigned char storeBase)
{
    Math::Vector4f v;
    float *__restrict pos = (float *)arg;
    float local_54 = 0.0f;
    CClientExoApp *app = g_clientExoApp;
    CutscenePlayer *pl = self->player;
    CCArea *area = pl ? pl->area : 0;
    bool bVar6 = pl->lightOcclusion;
    bool bVar8 = false;
    int cell = -1;
    if (bVar6 && app && area)
    {
        struct
        {
            Math::Vector4f pos;
            float x, y, z, w;
            int area;
        } loc;
        loc.x = 0.0;
        loc.y = 0.0;
        loc.z = 0.0;
        loc.area = (int)area->CGameObject_data.Get();
        Pathfinding::World *w = app->pathfindingWorld;
        *(__m128 *)&loc.pos = *(__m128 *)pos;
        if (w && w->GetCellData(&loc, 0, &cell))
        {
            bVar8 = cell != self->lightSubsetCell;
        }
    }
    if (self->mappedCreatureId != 0xffffffff)
    {
        if (app)
        {
            CCCreature *c = self->GetMappedCreature();
            if (c)
            {
                AnimBase *anim = c->GetAnimation();
                anim->SetPosition((Math::Vector4f *)pos);
                if (bVar6)
                {
                    c->SetLightSubsetIndex(cell);
                }
                CAppearance *ap = c->appearance;
                local_54 = 0.9f;
                if (ap)
                {
                    local_54 = ap->height * 0.5;
                }
            }
        }
    }
    else
    {
        if (self->model != 0)
        {
            self->model->SetPlaceXYZ((const float *)((Math::Vector4f *)pos));
            if (bVar6 && bVar8)
            {
                self->model->vfunction12(cell);
                self->lightSubsetCell = cell;
            }
        }
        else if (self->assembledEntity != 0)
        {
            self->assembledEntity->SetPosition((Math::Vector4f *)pos);
            if (bVar6 && bVar8 && self->assembledEntity->SetFlaggedMeshValue(cell))
                self->lightSubsetCell = cell;
        }
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2] + local_54;
    if (Vector3::NotEquals((const Vector3 *)&self->soundEmitter.position, (const Vector3 *)&v))
    {
        *(__m128 *)&self->soundEmitter.position = *(__m128 *)&v;
        self->soundEmitter.dirty = 1;
    }
    if (storeBase != 0)
    {
        *(__m128 *)&self->basePosition = *(__m128 *)pos;
    }
    *(__m128 *)&self->position = *(__m128 *)pos;
}
} // namespace

extern const double g_secondsPerAnimationFrame;
template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorContains(std::vector<T> *records, void *, const T *value);
}
} // namespace EC

template <>
__forceinline EC::Cutscene::Actor::Action *&ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::operator[](unsigned i)
{
    if (i < size())
        return std::vector<EC::Cutscene::Actor::Action *>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;
typedef WStringMap<FollowerEntry> FollowerMap;

// FUNCTION: 0x007E0DD0
template <> FollowerMap::WStringMap(FollowerEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x007E0E90
template <> FollowerMap::~WStringMap()
{
}

static FollowerMap s_followerAniHackEntries((FollowerEntry()));
template __declspec(noinline) FollowerEntry &FollowerMap::Map::operator[](const ECBase::ECString &);

static __forceinline const wchar_t &FollowerCharAt(const ECBase::ECString &s, unsigned i)
{
    return i <= s.size() ? s.c_str()[i] : s.c_str()[s.size()];
}

static __forceinline void AppendFollowerAnimation(FollowerMap &entries, const ECBase::ECString &key,
                                                  const ECBase::ECString &name, bool wildcard)
{
    if (wildcard)
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list1;
        list.push_back(name);
    }
    else
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list0;
        list.push_back(name);
    }
}
static __forceinline void CopyFollowerLookup(FollowerMap::FindResult &dst, const FollowerMap::FindResult &src)
{
    dst.it = src.it;
    dst.found = src.found;
}

// FUNCTION: 0x007E2210
bool EC::Cutscene::Actor::FindFollowerAniHackEntry(void **outEntry)
{
    static unsigned char s_loaded;

    if (!s_loaded)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x121);
        if (table != 0)
        {
            int colTag = table->FindColumn(0x88578372);
            int colTable = table->FindColumn(0x30420c44);
            int colAni = table->FindColumn(0x60b54bc5);
            int row = 0;
            if (0 < table->vf14())
            {
                do
                {
                    ECBase::ECString keyA, tableName, value;
                    if (table->GetStringByIndices(row, colTag, &keyA) &&
                        table->GetStringByIndices(row, colTable, &tableName) &&
                        table->GetStringByIndices(row, colAni, &value))
                    {
                        s_followerAniHackEntries.map[keyA].name = value;
                        GdaStore *store = g_rules->gdaStore;
                        C2DASource *sub = store->FindTableByName(&tableName);
                        if (sub != 0)
                        {
                            int colName = sub->FindColumn(0x43c8d895);
                            int j = 0;
                            if (0 < sub->vf14())
                            {
                                do
                                {
                                    ECBase::ECString cell;
                                    if (sub->GetStringByIndices(j, colName, &cell) && cell.size() != 0)
                                    {
                                        if (FollowerCharAt(cell, cell.size() - 1) == L'*')
                                        {
                                            AppendFollowerAnimation(
                                                s_followerAniHackEntries, keyA,
                                                cell.ToLowerAscii().CheckedSubstring(0, cell.size() - 1), true);
                                        }
                                        else
                                        {
                                            AppendFollowerAnimation(s_followerAniHackEntries, keyA,
                                                                    cell.ToLowerAscii() + L".ani", false);
                                        }
                                    }
                                } while (++j < sub->vf14());
                            }
                        }
                    }
                } while (++row < table->vf14());
            }
        }
        s_loaded = 1;
    }

    CCCreature *creature = GetMappedCreature();
    if (creature)
    {
        FollowerMap::FindResult entry;
        CopyFollowerLookup(entry, s_followerAniHackEntries.Find(creature->tagText.ToLowerAscii()));
        if (entry.found)
        {
            *outEntry = &entry.it->second;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007E33C0
void EC::Cutscene::Actor::ApplyFollowerAniHack()
{
    void *result = 0;
    if (FindFollowerAniHackEntry(&result))
    {
        followerEntryFound = true;
    }
    else
    {
        if (!usesPose || !poseHumanoid || appearanceType == 0xffff)
            return;
        unsigned char rule;
        g_rules->GetBool(2, appearanceType, 0x469e64c4, &rule);
        if (rule)
            return;
    }

    followerRuleApplied = true;
    const int count = actions.InlineSize();
    FollowerAniHackEntry *entry = static_cast<FollowerAniHackEntry *>(result);
    for (int i = count - 1; i >= 0; --i)
    {
        if (actions[i]->type != 4)
            continue;
        ActionPlayAnimation *anim = static_cast<ActionPlayAnimation *>(actions[i]);
        if (entry)
        {
            if (entry->list0.Contains(anim->name44))
                continue;
            for (unsigned k = 0; k < entry->list1.size(); ++k)
            {
                const ECBase::ECString &prefix = entry->list1[k];
                if (anim->name44.size() >= prefix.size() &&
                    anim->name44.CheckedSubstring(0, prefix.size()).EqualsNoCase(prefix))
                {
                    goto keepAction;
                }
            }
        }
        actions.RemoveAt(i);
    keepAction:;
    }

    pose = -1;
    previousPose = -1;
    treeName.Assign(L"");
    poseClip = !entry ? ECBase::ECString(L"pause") : entry->name;
    previousPoseClip.Assign(L"");
    transitionClip.Assign(L"");
    transitionLength = 0.0f;
    poseSpeed = 1.0f;
    transitionDelay = 0.0f;
}

// FUNCTION: 0x007E36B0
bool EC::Cutscene::Actor::Bind()
{
    if (bound)
        return false;
    if (!model)
    {
        if (mappedCreatureId == ~0u && !assembledEntity && mappingTag.size())
        {
            unsigned id;
            unsigned resolvedId;
            ECBase::ECString *tag = &mappingTag;
            if (!tag->StartsWith(L"HENCHMAN", 8))
            {
                resolvedId = player->ResolveTag(tag, 0);
                id = resolvedId;
            }
            else
            {
                do
                {
                    ++player->henchmanCounter;
                    resolvedId = player->ResolveTag(tag, player->henchmanCounter);
                    id = resolvedId;
                    if (resolvedId == ~0u)
                        goto create_model;
                } while (player->usedObjectIds.VectorContains(id));
            }
            if (resolvedId != ~0u && g_clientExoApp && !player->usedObjectIds.VectorContains(id))
            {
                CCObject *object = g_clientExoApp->GetObjectById(resolvedId);
                if (object)
                {
                    bool putBack;
                    if (!player->conversation || (player->stageAtCurrentLocation && IsPartyLeader(object)))
                        putBack = true;
                    else
                        putBack = false;
                    player->BindObjectToActor(actorId, object, putBack);
                    std::vector<int> *used = reinterpret_cast<std::vector<int> *>(&player->usedObjectIds);
                    used->push_back(reinterpret_cast<const int &>(id));
                }
            }
        }
    create_model:
        if (!model && mappedCreatureId == ~0u && !assembledEntity)
        {
            if (modelResRef.size())
            {
                if (crustTarget == -1)
                {
                    model = g_graphics->CreateModelNode(modelResRef, modelResRef, -1, -1, 0);
                }
                else
                {
                    Actor *target = player->FindActorById(crustTarget);
                    if (target)
                    {
                        Graphics::IBaseObject *handle = target->GetModelHandle();
                        model = static_cast<Graphics::IBaseObject *>(
                            g_graphics->CreateModelNodeFromFile(&modelResRef, &modelResRef, handle, -1, -1, 0));
                    }
                }
            }
            else if (creatureResRef.size())
            {
                CAppearance *app = &appearance;
                CAppearance::LoadFromCreatureTemplate(app, &creatureResRef);
                ClearUnmaskedSlots(app);
                assembledEntity = AnimBase::Create(app->GetModelKind(0));
                if (assembledEntity)
                {
                    assembledEntity->LodLevelFromBand(0, 0);
                    unsigned objectId = mappedCreatureId;
                    BuildAppearanceModel(app, assembledEntity, false, objectId);
                    typedef bool(__cdecl * EquipWeaponModelByteFn)(unsigned char, CAppearance *, AnimBaseWield *,
                                                                   volatile unsigned);
                    unsigned char slot = 3;
                    do
                    {
                        reinterpret_cast<EquipWeaponModelByteFn>(&EquipWeaponModel)(
                            slot, app, (AnimBaseWield *)assembledEntity, ~0u);
                        ++slot;
                    } while (slot < 5);
                    unsigned type = appearance.appearanceType;
                    appearanceType = (unsigned short)type;
                    AddOverlayTree();
                }
            }
        }
    }
    AnimBase *entity = GetEntity();
    if (entity)
        ForceModelLevel(entity);
    if (g_clientExoApp && bindRecord)
    {
        CCObject *object;
        if (mappedCreatureId != ~0u)
            object = g_clientExoApp->GetObjectById(mappedCreatureId);
        else
            object = g_clientExoApp->GetObjectById(bindRecord->objectId);
        if (object)
            player->BindObject(object);
    }
    if (model || mappedCreatureId != ~0u || assembledEntity)
        AddAnimationTree(&player->blendtree);
    for (unsigned i = 0; i < actions.size(); ++i)
        actions[i]->OnBind();
    if (g_clientExoApp && player->scene && (!bindRecord || player->ownsScene == 1))
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            creature->ResetVisualState();
            Graphics::ISceneInstance *scene = player->scene;
            creature->AddToScene(scene);
        }
        else if (model)
        {
            Graphics::ISceneInstance *scene = player->scene;
            scene->AddObject(model, true);
        }
        else if (assembledEntity)
        {
            Graphics::ISceneInstance *scene = player->scene;
            assembledEntity->AddToScene(scene);
        }
    }
    if (GetModelHandle())
    {
        GetModelHandle()->PresimulateEmitters();
        if (modelScale != 1.0f)
            GetModelHandle()->SetUniformScale(modelScale);
    }
    ECBase::ECDynArray<GraphicsStructures::ILight *> *components =
        static_cast<ECBase::ECDynArray<GraphicsStructures::ILight *> *>(GetModelComponents());
    if (components)
    {
        unsigned count = components->size();
        for (unsigned i = 0; i < count; ++i)
        {
            (*components)[i]->MarkPriority();
        }
    }
    reinterpret_cast<Core::Vector *>(&clipRecords)->VectorReserveIfLarger<ClipRecord>(playAnimationCount);
    if (mappedCreatureId != ~0u && g_clientExoApp)
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            __declspec(align(16)) CAppearance app;
            CAppearance *snapshot = creature->appearanceSnapshot;
            app.CopyFrom(snapshot);
            ClearUnmaskedSlots(&app);
            CAppearance *current = creature->appearance;
            if (app.IsDifferentFrom(current))
            {
                creature->SetAppearance(&app, false, false, false);
            }
            CAppearance *applied = creature->appearance;
            unsigned activeType = applied->appearanceType;
            appearanceType = (unsigned short)activeType;
            creature->GetAnimation()->SetBlendTreePriority((ECBase::ECString *)&player->blendtreeName, 0);
            if (appearanceType == 1000)
            {
                AnimBase *animation = creature->GetAnimation();
                float weight = CRules::GetGlobalFloat(0x17, 0x3fc13de1, 0.30000001192092896f);
                animation->weightRequests.SetRequest(1, 1, weight, -1.0f);
            }
        }
    }
    ApplyFollowerAniHack();
    UpdatePoseTransition();
    bound = true;
    return true;
}

static __forceinline void ScaleConversationTurn(float factor, const Math::Vector4f &turn, Math::Vector4f &offset)
{
    offset.x = factor * turn.x;
    offset.y = factor * turn.y;
    offset.z = factor * turn.z;
}
