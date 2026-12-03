// The original translation unit of the object 0x007D7180..0x007D7B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

bool EquipWeaponModel(unsigned char slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);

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

extern double g_secondsPerAnimationFrame;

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

// Proven Actor fields used by this action; the shared owner is still partial.
struct ActorLinkFields
{
    int pad0[0xe0 / 4];
    Math::Vector4f originPos;
    Quaternion originOri;
    int unk100[8];
    unsigned char flag120;
    unsigned char pad121[15];
    Math::Vector4f clipTravelPosition;
    Quaternion clipTravelOrientation;
};

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

#include "GraphicsStructures/CrustHookMap.h"

typedef std::vector<void *> HookList;

namespace EC
{
namespace Cutscene
{
class Actor::HookItem
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual ECBase::ECString *GetName();
};

class Actor::ModelHandle
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void *a);
    virtual void vf14(void *a);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual int vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual ModelHandle *vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    virtual void *vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0(ModelHandle *b, ModelHandle *c, int x, const Math::Vector4f *position,
                      const Quaternion *orientation);
    virtual void vfF4();
    virtual void vfF8(void *h);
};

} // namespace Cutscene

} // namespace EC

// From src/Conversation/0x007D7180_EC_Cutscene_Actor_CollectDependencies.cpp
// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(void *list)
{
    if (cameraTarget != -1)
    {
        Actor *a = player->FindActorById(cameraTarget);
        if (a != 0)
        {
            ((std::list<Actor *> *)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        actions[i]->CollectDependencies(list);
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D7210
void Actor::ActionLinkToActor::CollectDependencies(void *actorList)
{
    void *found = actor->player->FindActorById(actorId);
    if (found != 0)
    {
        static_cast<std::list<void *> *>(actorList)->push_back(found);
    }
}

} // namespace Cutscene

} // namespace EC

// From
// src/Conversation/0x007D7640_EC_Cutscene_Actor_FollowerAniHackEntry_FollowerAniHackEntry.cpp
// FUNCTION: 0x007D7640
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry &src)
    : name(src.name), list0(src.list0), list1(src.list1)
{
}

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;

typedef WStringMap<FollowerEntry> FollowerMap;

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

static __forceinline void ScaleConversationTurn(float factor, const Math::Vector4f &turn, Math::Vector4f &offset)
{
    offset.x = factor * turn.x;
    offset.y = factor * turn.y;
    offset.z = factor * turn.z;
}
