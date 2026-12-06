// The original translation unit of the object 0x007CCD70..0x007E45E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// From
// src/Conversation/0x007CE9A0_EC_Cutscene_Actor_ActionAnimateFace_Update.cpp
#include "PCH/GamePCH.h"
#include "EC/Cutscene/Actor/ClipRecord.h"
#include "Bezier.h"
#include <math.h>

static __forceinline float CubicCoordinate(const float points[4][2], unsigned int coordinate, float s)
{
    float u = 1.0 - s;
    float w0 = u * u * u;
    float w1 = 3.0 * u * u * s;
    float w2 = 3.0 * u * s * s;
    float w3 = s * s * s;
    return w1 * points[1][coordinate] + w0 * points[0][coordinate] + w2 * points[2][coordinate] +
           w3 * points[3][coordinate];
}

#include "Renderer/LightManagerDefault.h"
#include "SmartData/Attribute.h"
#include "CProjectileManager.h"
#include "CutscenePlayer.h"
#include <vector>
#include <algorithm>
#include <functional>
#include <xmmintrin.h>
#include <intrin.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_WriteBarrier)
#include "Core/Vector.h"
#include "Core/ListQueue.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/Action.h"
#include "EC/Cutscene/Curve.h"
#include "EC/ChunkManager.h"
#include "Gff4/GenericRef.h"
#include "Conversation.h"
#include "Resources.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "Stage.h"
#include "Quaternion.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "GraphicsStructures/Object.h"
#include "EclipseGame.h"
#include "LodManager.h"
#include "IAreaLayout.h"
#include "IGUISystem.h"
#include "CCPlaceable.h"
#include "Animation/AnimationManager.h"
#include "Renderer/FrameBufferEffects.h"
#include "GameModeController.h"
#include "GameModeMovie.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned int DAT_00AF046C;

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
#include "CRoom.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "AnimWeightRequests.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"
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
#include "LookAt.h"
#include "CRules.h"
#include "CAppearance.h"
#include "SoundEmitter.h"
#include "WStringMap.h"
#include <list>
#include <map>
#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

extern const double DAT_00ADE210;

extern Math::CollisionOutputParameter g_collisionOutputParameter;

class AnimBaseWield;

bool EquipWeaponModel(unsigned char slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);

bool BuildAppearanceModel(CAppearance *appearance, AnimBase *entity, bool mode, unsigned id);

#pragma inline_depth(0)

template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::~ECDynArray()
{
}

#pragma inline_depth()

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
    const ECBase::ECDynArray<unsigned int> *arr = static_cast<const ECBase::ECDynArray<unsigned int> *>(&values);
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

template <>
__forceinline EC::Cutscene::Actor::Action *&ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::operator[](unsigned i)
{
    if (i < size())
        return std::vector<EC::Cutscene::Actor::Action *>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}

#include "EclipsePrivate/CContent_FMOD.h"

void operator delete(void *p);

#include <stddef.h>

namespace
{
typedef EC::Cutscene::Actor::ActionSound StdLayoutPlayMovie;

typedef char StdOffset0_unk28[offsetof(StdLayoutPlayMovie, unk28) == 0x28 ? 1 : -1];

typedef char StdOffset0_unk2C[offsetof(StdLayoutPlayMovie, unk2C) == 0x2C ? 1 : -1];

typedef char StdOffset0_unk48[offsetof(StdLayoutPlayMovie, unk48) == 0x48 ? 1 : -1];

} // namespace

namespace EC
{
namespace Cutscene
{
__declspec(align(16)) struct PosBuf
{
    union {
        struct
        {
            float x;
            float y;
        } v;
        double d;
    };
    float z;
};

union Slot {
    float f;
    unsigned int u;
    bool b;
};

} // namespace Cutscene

} // namespace EC

typedef EC::Cutscene::Actor::ClipRecord ClipRecord;

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorIndexOf(std::vector<T> *records, void *, const T &value);

}

} // namespace EC

namespace Graphics
{
void SetFogOverride(const void *fog_or_null);

}

namespace Gff4
{
class TemplateRef
{
  public:
    int a, b, c, d;
};

} // namespace Gff4

#include "SoundEventInstance.h"
#include "WStringArray.h"

void __stdcall __ehvec_ctor(void *ptr, unsigned int size, int count, void(__thiscall *ctor)(void *),
                            void(__thiscall *dtor)(void *));

void *operator new[](unsigned int size);

void operator delete[](void *p);

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void(__thiscall *dtor)(void *));

#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "GameModeCutscene.h"
#include "GameModeDialog.h"

static __forceinline void ClearCutsceneSubtitle(GameModeController *controller, LocString &line)
{
    if (controller->GetGameMode() == 5)
    {
        GameModeCutscene *cutscene = static_cast<GameModeCutscene *>(controller->modes[5]);
        cutscene->ClearSubtitle(*line.GetText());
    }
}

// Use the caller-provided return slot for Actor::GetPosition.
#include "Graphics/IMoviePlayer.h"

// The sound calls take a pointer to a string the caller built.
static __forceinline ECBase::ECString *StringArgument(const ECBase::ECString &value)
{
    return const_cast<ECBase::ECString *>(&value);
}

namespace ECResMan
{
ResMan *Manager();

}

struct WStrBuf
{
    int pad[7];
};

namespace
{
typedef EC::Cutscene::Actor::ActionPlayMovie StdLayoutAnimateFace;

typedef char StdOffset0_path[offsetof(StdLayoutAnimateFace, path) == 0x28 ? 1 : -1];

typedef char StdOffset0_unk44[offsetof(StdLayoutAnimateFace, unk44) == 0x44 ? 1 : -1];

typedef EC::Cutscene::Actor::ActionAnimateFace StdLayoutClass2;

typedef char StdOffset0_wsA[offsetof(StdLayoutClass2, wsA) == 0x28 ? 1 : -1];

typedef char StdOffset0_wsB[offsetof(StdLayoutClass2, wsB) == 0x44 ? 1 : -1];

typedef char StdOffset0_field_0x60[offsetof(StdLayoutClass2, field_0x60) == 0x60 ? 1 : -1];

typedef char StdOffset0_pad_0061[offsetof(StdLayoutClass2, pad_0061) == 0x61 ? 1 : -1];

typedef char StdOffset0_field_0x64[offsetof(StdLayoutClass2, field_0x64) == 0x64 ? 1 : -1];

typedef char StdOffset0_loc68[offsetof(StdLayoutClass2, loc68) == 0x68 ? 1 : -1];

} // namespace

#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

#include "DoubleArray.h"

namespace ECMemory
{
void __cdecl Free(void *p);

}

#include "Core/PointerArray.h"

typedef std::vector<float *> NoiseVector;

void __cdecl CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType,
                                     bool correlated, float roughness, float rampIn, float rampOut, float **table,
                                     unsigned int *count);

static __forceinline unsigned char ReadByteById(Gff4::StructReader *r, unsigned id, unsigned char value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadByte(f, &value);
}

static __forceinline unsigned int ReadDwordById(Gff4::StructReader *r, unsigned id, unsigned value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadDword((unsigned *)f, &value);
}

static __forceinline float ReadFloatById(Gff4::StructReader *r, unsigned id, float value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadFloat(f, &value);
}

static __forceinline void AddOffset(Math::Vector4f *dst, __m128 deltaVal)
{
    dst->v = _mm_add_ps(deltaVal, dst->v);
}

static __forceinline void Sample(Math::Vector4f &delta, float *const &yaw, float *const &pitch, float *const &roll,
                                 int idx)
{
    delta.x = yaw[idx];
    delta.y = pitch[idx];
    delta.z = roll[idx];
}

static __forceinline void Sample(Math::Vector4f &v, EC::Cutscene::Curve *&x, EC::Cutscene::Curve *&y,
                                 EC::Cutscene::Curve *&z, float time)
{
    float a = x->ValueAt(time);
    float b = y->ValueAt(time);
    float c = z->ValueAt(time);
    v.x = a;
    v.y = b;
    v.z = c;
}

#include "FixedArray.h"
#include "Gff4/BlockRef.h"

extern ECBase::ECString g_emptyWString;

struct __declspec(align(16)) Quad
{
    float x, y, z, w;
};

struct __declspec(align(16)) QuatPair
{
    float x[4];
    float y[4];
};

namespace Gff4
{
static __forceinline unsigned char ByteById(StructReader &reader, unsigned id, unsigned char &value)
{
    TemplateView view;
    void *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadByte(field, &value);
}

static __forceinline float FloatById(StructReader &reader, unsigned id, float value)
{
    TemplateView view;
    void *field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadFloat(field, &value);
}

static __forceinline StructReader StructById(const StructReader &source, unsigned id)
{
    TemplateView view;
    StructReader &reader = const_cast<StructReader &>(source);
    return reader.GetStructField((Field *)reader.GetTemplateView(&view)->FindFieldById(id));
}

} // namespace Gff4

bool __cdecl SetModelGoreThreshold(AnimBaseWield *model, float goreLevel);

struct TemplateBuf
{
    int pad[4];
    ~TemplateBuf()
    {
    }
};

#include "AnimBaseWield.h"
#include "ProjectileCache.h"
#include "Clip.h"

template __declspec(noinline) void NoiseVector::resize(size_type);

struct __declspec(align(16)) AlignedVec3
{
    Vector3 v;
    float w;
};

#define PLAYER_STAGE(player) (reinterpret_cast<Stage *>(&(player)->stageData))

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

__forceinline void *operator new(unsigned int, Gff4::StructReader *p)
{
    return p;
}

#include "GraphicsStructures/CrustHookMap.h"

typedef std::vector<void *> HookList;

struct TemplateViewHolder
{
    int pad[4];
    ~TemplateViewHolder()
    {
    }
};

class CCParty;

class CClientExoApp;

#include <fvec.h>
#include <wchar.h>

static __forceinline Gff4::ListReader GetList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset = 0;
    if (field == 0 || (offset = *(int *)(reader.dataPtr + field->offset)) == -1)
    {
        result.first = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = 0xffffffff;
    }
    else
    {
        result.first = (unsigned int *)((char *)reader.image + reader.image->dataBase + offset);
        result.imageAddress = (unsigned int)reader.image;
        result.imageSize = reader.imageSize;
        result.elementType = (field->typeWord >> 16);
    }
    return result;
}

__forceinline Gff4::ListReader GetList(Gff4::StructReader *reader, Gff4::Field *f)
{
    Gff4::ListReader r;
    int iVar1 = 0;
    if (f == 0 || (iVar1 = *(int *)(reader->dataPtr + f->offset)) == -1)
    {
        r.first = 0;
        r.imageAddress = 0;
        r.imageSize = 0;
        r.elementType = 0xffffffff;
    }
    else
    {
        r.first = (unsigned int *)((char *)reader->image + reader->image->dataBase + iVar1);
        r.imageAddress = (unsigned int)reader->image;
        r.imageSize = reader->imageSize;
        r.elementType = (f->typeWord >> 16);
    }
    return r;
}

#include <stdlib.h>

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

#include <string.h>

static __forceinline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
}

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);

}

} // namespace EC

__forceinline double TimeValue(const volatile float &x)
{
    double t = x;
    return t;
}

void __cdecl _invalid_parameter_noinfo();

#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FrameBufferEffect.h"
#undef FindResource
#pragma intrinsic(_ReadBarrier)

typedef EC::Cutscene::Actor::ActionFrameBufferEffect FrameAction;

typedef FrameAction::Key Key;

typedef FrameAction::ParameterValue ParameterValue;

#include "Elem16.h"

namespace
{
typedef Elem16 StdLayoutClass3;

typedef char StdOffset0_list0[offsetof(StdLayoutClass3, list0) == 0x0 ? 1 : -1];

typedef char StdOffset0_d[offsetof(StdLayoutClass3, d) == 0xC ? 1 : -1];

} // namespace

template __declspec(noinline) void CurveVector::resize(size_type);

typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue ParameterValue;

typedef std::map<ECBase::ECString, ParameterValue> ParameterMap;

template __declspec(noinline) ParameterMap::_Nodeptr ParameterMap::_Mybase::_Buynode();

template __declspec(noinline) ParameterMap::iterator ParameterMap::_Mybase::erase(iterator, iterator);

template __declspec(noinline) void std::vector<ClipRecord>::push_back(const ClipRecord &);

static __forceinline void AddClip(ECBase::ECDynArray<ClipRecord> &clips, const ClipRecord &record)
{
    if (clips.IndexOf(record) == -1)
        clips.push_back(record);
}

// The emitter times are read as a FixedArray<double> (its s_default
// 0x00C38E78 past the end).
static __forceinline double &EmitterTime(FixedArray<double> &times, unsigned int i)
{
    return times[i];
}

static __forceinline void ReplaceExtension(ECBase::ECString &name, const ECBase::ECString &from,
                                           const ECBase::ECString &to)
{
    name.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline ECBase::ECString &StringAt(WStringArray &array, unsigned i)
{
    if (i >= array.count)
        return g_emptyWString;
    return array.items[i];
}

static __forceinline void Assign(Gff4::StructReader &item, const Gff4::StructReader &element, double &time)
{
    item.image = element.image;
    time = 0.0;
    item.imageSize = element.imageSize;
    item.typeIndex = element.typeIndex;
    item.dataPtr = element.dataPtr;
}

static __forceinline const wchar_t *ReadSpeakLineName(Gff4::StructReader *reader, unsigned id, const wchar_t *&fallback,
                                                      Gff4::TemplateView &view)
{
    fallback = L"";
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

static __forceinline Math::Vector4f operator+(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f r;
    *(__m128 *)&r = _mm_add_ps(*(const __m128 *)&a, *(const __m128 *)&b);
    return r;
}

static __forceinline Math::Vector4f operator-(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f r;
    *(__m128 *)&r = _mm_sub_ps(*(const __m128 *)&a, *(const __m128 *)&b);
    return r;
}

static __forceinline void Place(EC::Cutscene::Actor *a, const Math::Vector4f &v, int flag)
{
    a->SetStagePlace(&v, flag);
}

#include "EC/Cutscene/ActorMember168Core.h"
#include "EC/Cutscene/ActorMember168.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"
#include "ECBase/ECDynArrayOps.h"
#include "MessageRegistry.h"
#include "ConversationData.h"
#include "CAmbientDialogManager.h"
#include "ResourceHandle.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::list<void *>::push_back(void *const &);

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

#include "CCModule.h"
#include "AmbientDialogEntry.h"
#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ConversationFile.h"
#include "LocString.h"
#include "CCPlayer.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "MovementController.h"
#include "ObjectTimer.h"
#include "SEffectsHolder.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "PlotManager.h"
#include "CVirtualMachine.h"
#include <cstring>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

namespace EC
{
namespace Cutscene
{
template <class T> T *__fastcall VectorBackOrDefault(std::vector<T> *times);

}

} // namespace EC

// The tag's character at i, or its terminator when the tag is shorter (the same clamp as
// ECString::_Ptr_at_clamped 0x00403E00).

template __declspec(noinline) void std::vector<EC::Cutscene::Curve *>::resize(unsigned int);

extern const unsigned int DAT_00AF0468;

float g_shadowRangeOverrideSq = -1.0f;

using ECBase::ECString;

using Gff4::StructReader;

static __forceinline Gff4::Field *FieldById(StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline const wchar_t *ReadText(StructReader *reader, unsigned id, const wchar_t *fallback)
{
    return static_cast<const wchar_t *>(reader->ReadStringPtr(FieldById(reader, id), &fallback));
}

static __forceinline bool ReadFlag(StructReader *reader, unsigned id, unsigned char value, unsigned char &fallback)
{
    fallback = value;
    return reader->ReadByte(FieldById(reader, id), &fallback) != 0;
}

static __forceinline float ReadReal(StructReader *reader, unsigned id, const float &value)
{
    float fallback = value;
    return reader->ReadFloat(FieldById(reader, id), &fallback);
}

static __forceinline unsigned PreloadCount(const char *data, unsigned offset)
{
    if (data && offset != ~0u)
    {
        unsigned value;
        memcpy(&value, data + offset, sizeof(value));
        return value;
    }
    return 0;
}

template <bool SplitAdd> static __forceinline Gff4::ListReader ReadListImpl(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset;
        memcpy(&offset, reader->dataPtr + fieldOffset, sizeof(offset));
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned address;
            if (SplitAdd)
            {
                unsigned data = base + image->dataBase;
                address = data + offset;
            }
            else
            {
                address = base + image->dataBase + offset;
            }
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static __forceinline Gff4::ListReader ReadList(StructReader *reader, unsigned id)
{
    return ReadListImpl<false>(reader, id);
}

static __forceinline Gff4::ListReader ReadCurveList(StructReader *reader, unsigned id)
{
    return ReadListImpl<true>(reader, id);
}

static __forceinline Gff4::ListPtr ReadActionList(StructReader *reader, unsigned id)
{
    Gff4::ListPtr result;
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset;
        memcpy(&offset, reader->dataPtr + fieldOffset, sizeof(offset));
        if (offset != -1)
        {
            Gff4::ImageHeader *image = reader->image;
            result.imageSize = reader->imageSize;
            result.list = reinterpret_cast<unsigned *>(reinterpret_cast<char *>(image) + image->dataBase + offset);
            result.block = reinterpret_cast<Gff4::Block *>(image);
            return result;
        }
    }
    result.list = 0;
    result.block = 0;
    result.imageSize = 0;
    return result;
}

bool EquipWeaponModel(unsigned int slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);

template __declspec(noinline) std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorContains(std::vector<T> *records, void *, const T *value);

}

} // namespace EC

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;

typedef WStringMap<FollowerEntry> FollowerMap;

template <> FollowerMap::WStringMap(FollowerEntry value);
template <> FollowerMap::~WStringMap();

FollowerMap s_followerAniHackEntries((FollowerEntry()));

// FUNCTION: 0x00AD3300 `dynamic initializer for 'ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::Key>::s_default''
template <>
EC::Cutscene::Actor::ActionFrameBufferEffect::Key
    ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::Key>::s_default =
        EC::Cutscene::Actor::ActionFrameBufferEffect::Key();

// FUNCTION: 0x00AD3320 `dynamic initializer for 'ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::s_default''
template <>
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue
    ECBase::ECDynArray<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::s_default =
        EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue();

static __forceinline Key *KeyAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &ECBase::ECDynArray<Key>::s_default;
}

static __forceinline Key *DefaultAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        Key *found = (Key *)((char *)keys.RawFirst() + off);
        _ReadWriteBarrier();
        return found;
    }
    _ReadWriteBarrier();
    return &ECBase::ECDynArray<Key>::s_default;
}

static __forceinline Key *KeyAtUncached(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &ECBase::ECDynArray<Key>::s_default;
}

static __forceinline ParameterValue *ParamAt(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (parameters.RawFirst() == 0 || j >= (unsigned)(parameters.RawLast() - parameters.RawFirst()))
        return &ECBase::ECDynArray<ParameterValue>::s_default;
    _ReadWriteBarrier();
    return (ParameterValue *)((char *)parameters.RawFirst() + off);
}

static __forceinline ParameterValue *ParamAtTarget(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (j < parameters.InlineSize())
    {
        _ReadWriteBarrier();
        return (ParameterValue *)((char *)parameters.RawFirst() + off);
    }
    return &ECBase::ECDynArray<ParameterValue>::s_default;
}

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

inline void PushBackUnique(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
}

__forceinline int GetLocalIntHelper(ScriptVariableTable *sb, unsigned int index)
{
    int key[2] = {0, (int)index};
    return sb->ForScript_GetLocalInt((const ScriptVariableKey *)key);
}

__forceinline SmartData::Attribute<unsigned int, ObjectIDMemberLookup> *GetPartyLeader(CCParty *party)
{
    return &party->leader;
}

__forceinline bool ContainsUInt(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    return v.VectorContains(value);
}

// From src/Conversation/0x007CCD70_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CCD70
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ECBase::ECString &n, const ECBase::ECString &clipName, float start,
                                            float stop, void *action)
    : name(n), desc(clipName)
{
    f38 = start;
    i40 = (int)action;
    f3c = stop;
}

// FUNCTION: 0x007CCDF0
float __cdecl Bezier::SolveParameter(const float points[4][2], float t)
{
    float hi = 1.0f;
    float lo = 0.0f;
    unsigned char iterations = 0;
    float mid;
    while (iterations < 20)
    {
        ++iterations;
        mid = (hi - lo) * 0.5 + lo;
        float err = CubicCoordinate(points, 0, mid) - t;
        if (fabsf(err) <= 1e-05f)
        {
            break;
        }
        if (err > 0.0f)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    return mid;
}

// FUNCTION: 0x007CCEF0
float __cdecl Bezier::ValueAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return CubicCoordinate(points, 1, s);
}

// FUNCTION: 0x007CCF90
float __cdecl Bezier::DerivativeAt(const float points[4][2], float t)
{
    float s = SolveParameter(points, t);
    return ((3.0 - s * 12.0) + s * 9.0 * s) * points[1][1] + points[0][1] * ((s * 6.0 - 3.0 * s * s) - 3.0) +
           points[2][1] * (s * 6.0 - s * 9.0 * s) + points[3][1] * (3.0 * s * s);
}

// Original-exe bug: the value != 0 branch writes `flags &= 1` (clearing bits 1..7 and keeping bit 0,
// which is never set) instead of `flags |= 1`, even though AreResourcesLoaded tests `flags & 1` for
// blocking Resources::WaitLoaded and MakeLineCutscene calls SetBlockingLoad(1).
// FUNCTION: 0x007CD010
void CutscenePlayer::SetBlockingLoad(unsigned char value)
{
    if (value != 0)
    {
        flags &= 1;
        return;
    }
    flags &= 0xfe;
}

// FUNCTION: 0x007CD030
void CutscenePlayer::SetStageAtCurrentLocation(bool value)
{
    stageAtCurrentLocation = value;
}

// FUNCTION: 0x007CD040
void CutscenePlayer::SetStageSpeaker(unsigned int speakerId)
{
    stageSpeakerId = speakerId;
}

// FUNCTION: 0x007CD050
void CutscenePlayer::SetView(void *position, void *orientation, float fov)
{
    *(__m128 *)&viewPosition = *(__m128 *)position;
    float *o = (float *)orientation;
    viewOrientation.x = o[0];
    viewOrientation.y = o[1];
    viewOrientation.z = o[2];
    viewOrientation.w = o[3];
    viewFov = fov;
}

// FUNCTION: 0x007CD0A0
unsigned int CutscenePlayer::ResolveTag(void *tag, int n)
{
    int local;
    *((unsigned char *)&local + 3) = 0;
    return Conversation::ResolveObjectTag(static_cast<ECBase::ECString *>(tag), ownerId, 0, n,
                                          (unsigned char *)&local + 3);
}

// FUNCTION: 0x007CD0D0
bool CutscenePlayer::Start()
{
    flags = flags | 2;
    bool r = (state == 2);
    playedThrough = false;
    return r;
}

// FUNCTION: 0x007CD0F0
void CutscenePlayer::Skip()
{
    float c = clock;
    flags &= 0xfd;
    state = 7;
    if (c >= runTime)
    {
        playedThrough = true;
    }
}

// FUNCTION: 0x007CD120
void *CutscenePlayer::FindConversationParticipant(unsigned int id)
{
    if (conversation != 0)
    {
        return conversation->FindParticipant(id);
    }
    return 0;
}

// FUNCTION: 0x007CD140
void EC::Cutscene::Actor::SetMappedObject(unsigned int objectId)
{
    mappedCreatureId = objectId;
    modelNotOwned = true;
}

void ProfileLoadTag(int);

bool IsLogSuppressed();

// From src/Conversation/0x007CD160_EC_Cutscene_Actor_ForceModelLevel.cpp
// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase *modelHolder)
{
    if (modelHolder != 0)
    {
        ProfileLoadTag(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        ProfileLoadTag(9);
    }
}

// FUNCTION: 0x007CD1C0
void EC::Cutscene::Actor::ClearUnmaskedSlots(void *appearance)
{
    CAppearance *a = (CAppearance *)appearance;
    if ((inventoryMask & 1) == 0)
        a->ClearInventorySlot(0, 0);
    if ((inventoryMask & 2) == 0)
    {
        a->ClearInventorySlot(1, 0);
        a->ClearInventorySlot(2, 0);
    }
    if ((inventoryMask & 4) == 0)
        a->ClearInventorySlot(4, 0);
    if ((inventoryMask & 8) == 0)
        a->ClearInventorySlot(5, 0);
    if ((inventoryMask & 0x10) == 0)
        a->ClearInventorySlot(6, 0);
    if ((inventoryMask & 0x20) == 0)
        a->ClearInventorySlot(7, 0);
}

// FUNCTION: 0x007CD250
void *EC::Cutscene::Actor::FindConversationParticipant()
{
    return player->FindConversationParticipant(mappedCreatureId);
}

// FUNCTION: 0x007CD270
void *EC::Cutscene::Actor::GetModelComponents()
{
    void *r = 0;
    if (model)
    {
        r = model->slot45();
    }
    return r;
}

// FUNCTION: 0x007CD290
bool CutscenePlayer::IsFinished()
{
    if (state == 6)
    {
        return true;
    }
    if (playUntilVoCompletes)
    {
        return ended && speakingLines == 0;
    }
    return ended;
}

// From src/Conversation/0x007CD2D0_EC_Cutscene_Actor_ActionSound_Stop.cpp
// FUNCTION: 0x007CD2D0
void EC::Cutscene::Actor::ActionSound::Stop()
{
    if (unk28 != 0)
    {
        unk28->Stop(1);
        unk48 = 0;
    }
}

// From src/Conversation/0x007CD2F0_EC_Cutscene_Actor_ActionSound_SetPaused.cpp
// FUNCTION: 0x007CD2F0
void EC::Cutscene::Actor::ActionSound::SetPaused(bool paused)
{
    if (unk28 != 0)
    {
        if (paused)
        {
            unk28->Pause();
            return;
        }
        unk28->Resume();
    }
}

// From
// src/Conversation/0x007CD310_EC_Cutscene_Actor_ActionHeadtracking_WantsSubsteps.cpp
// FUNCTION: 0x007CD310
bool EC::Cutscene::Actor::ActionHeadtracking::WantsSubsteps()
{
    CutscenePlayer *pCVar1 = actor->player;
    return !pCVar1->seekMode || pCVar1->periodicRealignment;
}

// From
// src/Conversation/0x007CD340_EC_Cutscene_Actor_ActionHeadtracking_Reset.cpp
// FUNCTION: 0x007CD340
void EC::Cutscene::Actor::ActionHeadtracking::Reset()
{
    unk34 = 0.0f;
}

// FUNCTION: 0x007CD350
void EC::Cutscene::Actor::ActionPlayAnimation::Reset()
{
    extendedGadApplied = false;
}

// From
// src/Conversation/0x007CD360_EC_Cutscene_Actor_ActionPlayAnimation_ResetAppliedGad.cpp
// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    __declspec(align(16)) Math::Vector4f zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad.v = *(__m128 *)&zero;
    const Math::VectorUA4f *u = Math::VectorUA4f::UnitW();
    appliedGadRotation.x = u->x;
    appliedGadRotation.y = u->y;
    appliedGadRotation.z = u->z;
    appliedGadRotation.w = u->w;
}

// From
// src/Conversation/0x007CD3C0_EC_Cutscene_Actor_ActionJumpToPlace_OnBind.cpp
// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f)
    {
        this->Update(0.0f, 0.0f);
    }
}

// From src/Conversation/0x007CD3F0_EC_Cutscene_Actor_ActionSetFog_Reset.cpp
// FUNCTION: 0x007CD3F0
void EC::Cutscene::Actor::ActionSetFog::Reset()
{
    Graphics::SetFogOverride(0);
}

// From src/Conversation/0x007CE6F0_EC_Cutscene_Actor_ActionSetFog_Update.cpp

// FUNCTION: 0x007CD400
void SoundEmitter::SetFromRotation(const Quaternion *quat)
{
    __declspec(align(16)) Vector3 up(0.0f, 1.0f, 0.0f);
    Math::Vector4f r;
    Quaternion::RotateVector(&r, quat, &up);
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&direction), reinterpret_cast<const Vector3 *>(&r)))
    {
        direction.v = r.v;
        dirty = 1;
    }
}

// From src/Core/0x007CD750_WStringArray_WStringArray.cpp
// FUNCTION: 0x007CD750
WStringArray::WStringArray(unsigned int count)
{
    this->items = 0;
    this->count = count;
    if (count > 0)
    {
        this->items = new ECBase::ECString[count];
    }
}

// From src/Conversation/0x007CD7F0_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CD7F0
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ClipRecord &src) : name(src.name), desc(src.desc)
{
    f38 = src.f38;
    f3c = src.f3c;
    i40 = src.i40;
}

// From src/Core/0x004C0350_WideEqualNoCase.cpp
// Candidate for 0x004C0350 WideEqualNoCase.

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern const unsigned int g_crc32Table[256];

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// FUNCTION: 0x007CD860
double __cdecl GetDoubleAtOffset(char *base, int offset)
{
    return *(double *)(base + offset);
}

template <> void FixedArray<double>::Resize(unsigned int n);

namespace EC
{
namespace Cutscene
{
class Actor;

}

} // namespace EC

// FUNCTION: 0x007CD930 std::_Find<EC::Cutscene::Actor::ClipRecord *,EC::Cutscene::Actor::ClipRecord>
template <>
inline EC::Cutscene::Actor::ClipRecord *std::_Find(EC::Cutscene::Actor::ClipRecord *first,
                                                   EC::Cutscene::Actor::ClipRecord *last,
                                                   const EC::Cutscene::Actor::ClipRecord &val)
{
    for (; first != last; ++first)
    {
        if (first->name == val.name && first->desc == val.desc && first->f38 == val.f38 && first->f3c == val.f3c &&
            first->i40 == val.i40)
            break;
    }
    return first;
}

// FUNCTION: 0x007CDC40
void CutscenePlayer::SetStage(void *position, void *orientation)
{
    if (stageResRef.size() != 0)
    {
        *(__m128 *)&stagePosition = *(__m128 *)position;
        float *o = (float *)orientation;
        stageOrientation.x = o[0];
        stageOrientation.y = o[1];
        stageOrientation.z = o[2];
        stageOrientation.w = o[3];
    }
}

// FUNCTION: 0x007CDC90
void CutscenePlayer::GetCameraView(void *outPosition, void *outOrientation, float *outFov)
{
    *(__m128 *)outPosition = *(__m128 *)&viewPosition;
    float *o = (float *)outOrientation;
    o[0] = viewOrientation.x;
    o[1] = viewOrientation.y;
    o[2] = viewOrientation.z;
    o[3] = viewOrientation.w;
    Graphics::ICamera *cfg = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    double fov = viewFov;
    *outFov = (float)(fov / cfg->GetAspectRatio());
}

// FUNCTION: 0x007CDD10
CCCreature *EC::Cutscene::Actor::GetMappedCreature()
{
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        return g_clientExoApp->GetCreatureById(mappedCreatureId);
    }
    return 0;
}

// FUNCTION: 0x007CDD30
Math::Vector4f EC::Cutscene::Actor::GetPosition()
{
    Math::Vector4f out;
    if (mappedCreatureId != 0xffffffff)
    {
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                Math::Vector4f local;
                float *r = static_cast<float *>(creature->GetAnimation()->GetPosition(&local));
                _mm_store_ps(&out.x, _mm_load_ps(r));
                return out;
            }
        }
        return out;
    }
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (model != 0)
    {
        AlignedVec3 v;
        float *r = static_cast<float *>(
            v.v.FromHomogeneous(const_cast<Math::Vector4f *>(&static_cast<const Math::Vector4f &>(model->GetPlace()))));
        _mm_store_ps(&out.x, _mm_load_ps(r));
        return out;
    }
    if (assembledEntity != 0)
    {
        Math::Vector4f v;
        float *r = static_cast<float *>(assembledEntity->GetPosition(&v));
        _mm_store_ps(&out.x, _mm_load_ps(r));
    }
    return out;
}

// FUNCTION: 0x007CDDE0
void EC::Cutscene::Actor::SetOrientation(const Quaternion &quaternion, bool storeAlso)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature)
            {
                creature->GetAnimation()->SetOrientation((void *)&quaternion);
            }
        }
    }
    else
    {
        if (model != 0)
        {
            ((Graphics::IBaseObject *volatile &)model)->SetOrientation(&quaternion);
        }
        else
        {
            AnimBase *anim = assembledEntity;
            if (anim)
                anim->SetOrientation((void *)&quaternion);
        }
    }
    soundEmitter.SetFromRotation(&quaternion);
    if (storeAlso)
    {
        baseOrientation.x = quaternion.x;
        baseOrientation.y = quaternion.y;
        baseOrientation.z = quaternion.z;
        baseOrientation.w = quaternion.w;
    }
    orientation.x = quaternion.x;
    orientation.y = quaternion.y;
    orientation.z = quaternion.z;
    orientation.w = quaternion.w;
}

// FUNCTION: 0x007CDEA0
void *EC::Cutscene::Actor::GetOrientation(void *outQuaternion)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                void *q = outQuaternion;
                creature->GetAnimation()->GetOrientation(q);
                return outQuaternion;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            Quaternion *q = static_cast<Quaternion *>(outQuaternion);
            __assume(q != 0);
            new (q) Quaternion(model->GetOrientation());
            return outQuaternion;
        }
        if (assembledEntity != 0)
        {
            assembledEntity->GetOrientation(outQuaternion);
            return outQuaternion;
        }
    }
    float *o = (float *)outQuaternion;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    o[3] = 1.0f;
    return outQuaternion;
}

// FUNCTION: 0x007CDF30
void EC::Cutscene::Actor::AddAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName, float time)
{
    if (!clipName->empty())
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mapped = GetMappedCreature();
                if (mapped != 0)
                {
                    static_cast<SEffectsHolder *>(mapped)->GetAnimation()->SetCurrentAnimationByName(
                        clipName, 0.0f, -1.0f, time, treeName, false);
                }
            }
        }
        else
        {
            if (model != 0)
            {
                char cVar1;
                ECBase::ECString local_2c(*treeName);
                {
                    cVar1 = local_2c.EndsWithNoCase(L".anb", 4);
                }
                if (cVar1 != 0)
                    local_2c.resize(local_2c.size() - 4);
                Graphics::IAnimatable *node = model->AsAnimatable();
                node->PlayAnimationNode(&local_2c, clipName, 0.0f, time);
            }
            else
            {
                if (assembledEntity != 0)
                    assembledEntity->PlayAnimationByName(clipName, treeName, 0.0f, time, 1.0f, -1.0f);
            }
        }
    }
}

// FUNCTION: 0x007CE0D0
void EC::Cutscene::Actor::SetAnimationWeight(ECBase::ECString *treeName, ECBase::ECString *clipName, float weight)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mc = GetMappedCreature();
                if (mc != 0)
                {
                    AnimBase *p = static_cast<SEffectsHolder *>(mc)->GetAnimation();
                    p->SetWeight(clipName, weight, -1.0f, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SetAnimationNodeWeight(treeName, *clipName, weight, -1.0f);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetWeight(clipName, weight, -1.0f, treeName);
            return;
        }
    }
}

// FUNCTION: 0x007CE1B0
void EC::Cutscene::Actor::SetAnimationTime(void *treeName, void *clipName, float clipTime)
{
    if (((int *)clipName)[5] != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *c = GetMappedCreature();
                if (c != 0)
                {
                    AnimBase *p = c->GetAnimation();
                    p->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
                    return;
                }
            }
        }
        else
        {
            if (model != 0)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SeekAnimationNode(treeName, clipName, clipTime, player->animSoundEvents);
                return;
            }
            if (assembledEntity != 0)
            {
                assembledEntity->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
            }
        }
    }
}

// FUNCTION: 0x007CE290
void EC::Cutscene::Actor::RemoveAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *creature = GetMappedCreature();
                if (creature != 0)
                {
                    AnimBase *sub = static_cast<SEffectsHolder *>(creature)->GetAnimation();
                    sub->StopAnimation(*clipName, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *obj = model->AsAnimatable();
                obj->StopAnimationNode(treeName, *clipName);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->StopAnimation(*clipName, treeName);
        }
    }
}

// FUNCTION: 0x007CE330
void EC::Cutscene::Actor::PlayOrUpdateAnimation(bool *playing, void *treeName, void *clipName, float clipTime,
                                                float weight)
{
    if (*playing != false)
    {
        SetAnimationWeight((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, weight);
        SetAnimationTime(treeName, clipName, clipTime);
        return;
    }
    AddAnimation((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, clipTime);
    SetAnimationWeight((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, weight);
    *playing = true;
}

// FUNCTION: 0x007CE3A0
FacialAnimation::FacialAnimationPlayer *EC::Cutscene::Actor::GetFacialAnimationPlayer()
{
    Graphics::IBaseObject *piVar3;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp == 0)
        {
            return 0;
        }
        CCCreature *pvVar1 = GetMappedCreature();
        if (pvVar1 == 0)
        {
            return 0;
        }
        AnimBase *iVar2 = pvVar1->GetAnimation();
        piVar3 = iVar2->modelLods->currentModel;
    }
    else
    {
        if (model != 0)
        {
            piVar3 = model;
        }
        else
        {
            if (assembledEntity == 0)
            {
                return 0;
            }
            piVar3 = assembledEntity->modelLods->currentModel;
        }
    }
    if (piVar3 != 0)
    {
        FacialAnimation::IFaceAnimatable *face = piVar3->AsFaceAnimatable();
        if (face != 0)
        {
            return face->GetFacialAnimationPlayer();
        }
    }
    return 0;
}

// FUNCTION: 0x007CE410
void EC::Cutscene::Actor::ResetModel()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                creature->GetAnimation()->SetModelVisibleFlag();
                return;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            model->SetFlagBits(0x20);
            model->SetTransformsDirty(true);
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetModelVisibleFlag();
            return;
        }
    }
}

// FUNCTION: 0x007CE490
void EC::Cutscene::Actor::UpdatePoseTransition()
{
    transitionClip.Assign(L"");
    Conversation::Participant *p = static_cast<Conversation::Participant *>(FindConversationParticipant());
    if (p != 0)
    {
        if (p->poseId != -1)
        {
            previousPose = p->poseId;
        }
        p->poseId = pose;
        poseTimeIn = p->poseTime;
        p->ambientAnimPattern = ambientAnimPattern;
    }
    if (!followerRuleApplied)
    {
        transitionLength = 0.0f;
        int iVar1 = previousPose;
        if (iVar1 == -1)
        {
            transitionDelay = 0.0f;
        }
        if (pose == iVar1 || iVar1 == -1)
        {
            transitionDelay = 0.0f;
        }
        else
        {
            ECBase::ECString::Format(&previousPoseClip, L"pose_%d", iVar1);
            ECBase::ECString::Format(&transitionClip, L"transition_%d_%d", previousPose, pose);
            if (p != 0)
            {
                p->poseTime = 0.0f;
                return;
            }
        }
    }
}

// FUNCTION: 0x007CE560
void EC::Cutscene::Actor::DispatchMappedCreatureAnimationSounds()
{
    if (mappedCreatureId != 0xffffffff && player->animSoundEvents && g_clientExoApp != 0)
    {
        CCCreature *obj = GetMappedCreature();
        if (obj != 0)
        {
            obj->DispatchAnimationEvents(true);
        }
    }
}

// FUNCTION: 0x007CE5A0
CAppearance *EC::Cutscene::Actor::GetAppearanceRecord()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                return creature->appearance;
            }
        }
    }
    else if (assembledEntity != 0)
    {
        return &appearance;
    }
    return 0;
}

// FUNCTION: 0x007CE5E0
float EC::Cutscene::Actor::GetHeight()
{
    CAppearance *rec = GetAppearanceRecord();
    if (rec != 0)
    {
        return rec->height;
    }
    return 1.75f;
}

// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *c = GetMappedCreature();
            if (c != 0)
            {
                c->GetAnimation()->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0)
    {
        model->AsAnimatable()->ResetHeadBaseNodeToRest();
        return;
    }
    if (assembledEntity != 0)
    {
        assembledEntity->ForwardAnimatable9C();
    }
}

// FUNCTION: 0x007CE660
void EC::Cutscene::Actor::ActionSpeakLine::Stop()
{
    FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(true, true);
    }
    if (voiceEvent != 0)
    {
        if (voiceEvent->IsPlaying(1))
        {
            voiceEvent->Stop(1);
        }
    }
    playbackAttempted = 0;
    isSpeaking = 0;
    voiceWasPlaying = 0;
}

// FUNCTION: 0x007CE6B0
void EC::Cutscene::Actor::ActionSpeakLine::SetPaused(bool paused)
{
    if (actor->GetFacialAnimationPlayer() == 0)
    {
        if (voiceEvent != 0)
        {
            if (voiceEvent->IsPlaying(1))
            {
                if (paused)
                {
                    voiceEvent->Pause();
                    return;
                }
                voiceEvent->Resume();
            }
        }
    }
}

// FUNCTION: 0x007CE6F0
void EC::Cutscene::Actor::ActionSetFog::Update(float dt, float tLocal)
{
    struct __declspec(align(16)) FogBlock
    {
        float a, b, c, d;
        float f40;
        float f44;
        float f48;
    } local;
    local.f44 = this->field_0x44;
    *(__m128 *)&local = this->fog.value;
    local.f40 = this->field_0x40;
    local.f48 = this->field_0x48;
    Graphics::SetFogOverride(this->field_0x28 ? &local : 0);
}

// From src/Conversation/0x007CE740_EC_Cutscene_Actor_ActionPlayMovie_Update.cpp
// FUNCTION: 0x007CE740
void EC::Cutscene::Actor::ActionPlayMovie::Update(float dt, float tLocal)
{
    if (actor->player->state != 5)
    {
        if (unk44 == 0)
        {
            if (tLocal < 0.001 && tLocal - dt <= 0.0)
            {
                Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
                m->Play(path, false);
                SoundManager::Get()->PlayOneShot(StringArgument(L"audio_categories/ducking/OnMovie"), 0, false, 0);
                unk44 = 1;
            }
            Graphics::IMoviePlayer *m2 = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            m2->SetElapsedTime(tLocal);
        }
        else
        {
            dt = stop - start;
            if (tLocal >= dt)
            {
                Stop();
                return;
            }
            Graphics::IMoviePlayer *m3 = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            m3->SetElapsedTime(tLocal);
        }
    }
}

// From src/Conversation/0x007CE880_EC_Cutscene_Actor_ActionPlayMovie_Stop.cpp
// FUNCTION: 0x007CE880
void EC::Cutscene::Actor::ActionPlayMovie::Stop()
{
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->Stop();
        SoundManager::Get()->StopByPath(StringArgument(L"audio_categories/ducking/OnMovie"));
        unk44 = 0;
    }
}

// From src/Conversation/0x007CE920_EC_Cutscene_Actor_ActionPlayMovie_Reset.cpp
// FUNCTION: 0x007CE920
void EC::Cutscene::Actor::ActionPlayMovie::Reset()
{
    if (actor->player->state != 5)
    {
        Stop();
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->ClearPreloaded();
    }
}

// From src/Conversation/0x007CE960_EC_Cutscene_Actor_ActionAnimateFace_Stop.cpp
// FUNCTION: 0x007CE960
void EC::Cutscene::Actor::ActionAnimateFace::Stop()
{
    EC::Cutscene::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(1, 1);
    }
    field_0x60 = 0; // pendingStart
}

// From
// src/Conversation/0x007CE990_EC_Cutscene_Actor_ActionAnimateFace_SetPaused.cpp
// FUNCTION: 0x007CE990
void EC::Cutscene::Actor::ActionAnimateFace::SetPaused(bool paused)
{
    actor->GetFacialAnimationPlayer();
}

// FUNCTION: 0x007CE9A0
void EC::Cutscene::Actor::ActionAnimateFace::Update(float dt, float tLocal)
{
    if (!(tLocal < 0.001) || !((tLocal - dt) <= 0.0) || actor->player->seekMode != 0)
    {
        EC::Cutscene::CutscenePlayer *p = actor->player;
        if (p->state == 5 && p->seekMode != 0 && wsA.size() != 0 && wsB.size() != 0)
        {
            FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
            ECBase::ECString *a = &wsA;
            if (mgr->LoadAnimSet(a))
            {
                EC::Cutscene::FacialAnimationPlayer *pl = actor->GetFacialAnimationPlayer();
                if (pl != 0)
                {
                    pl->SeekAnimation(a, &wsB, (double)tLocal, field_0x64);
                }
            }
        }
    }
    else
    {
        // field_0x60 is pendingStart: set when PlayAnimation succeeds, cleared once IsPlaying() becomes true (or on
        // Stop).
        if (field_0x60 != 0)
            goto LAB_007ceab1;
        if (wsA.size() != 0 && wsB.size() != 0)
        {
            FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
            ECBase::ECString *a = &wsA;
            if (mgr->LoadAnimSet(a))
            {
                EC::Cutscene::FacialAnimationPlayer *pl = actor->GetFacialAnimationPlayer();
                if (pl != 0 && pl->PlayAnimation(&wsA, &wsB, 0, field_0x64, false))
                {
                    field_0x60 = 1; // pendingStart
                }
            }
        }
    }
    if (field_0x60 == 0)
        return;
LAB_007ceab1: {
    EC::Cutscene::FacialAnimationPlayer *pl = actor->GetFacialAnimationPlayer();
    if (pl != 0 && pl->IsPlaying())
    {
        field_0x60 = 0; // pendingStart
    }
}
}

// From src/Resources/0x007CEC90_Gff4_StructReader_ReadDouble.cpp
// FUNCTION: 0x007CEC90
double Gff4::StructReader::ReadDouble(void *field, double *default_)
{
    if (field != 0)
    {
        unsigned int local[2];
        unsigned int *q = GetQword_0x0(local);
        char *obj = *(char **)q;
        int rel = *(int *)(obj + 0x18);
        char *base = obj + rel;
        return GetDoubleAtOffset(base, ((int *)field)[2] + (int)dataPtr - (int)base);
    }
    return *default_;
}

// From src/Core/0x007CECE0_WStringArray_Clear.cpp
// FUNCTION: 0x007CECE0
void WStringArray::Clear()
{
    if (this->items)
    {
        delete[] this->items;
    }
    this->items = 0;
    this->count = 0;
}

// From src/Core/0x007CED20_WStringArray_Resize.cpp
// FUNCTION: 0x007CED20
void WStringArray::Resize(unsigned int count)
{
    if (count > 0)
    {
        ECBase::ECString *newItems = new ECBase::ECString[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            newItems[i] = this->items[i];
        }
        if (this->items)
        {
            delete[] this->items;
        }
        this->count = count;
        this->items = newItems;
    }
    else
    {
        Clear();
    }
}

// FUNCTION: 0x007CEE30 ECBase::ECDynArray<EC::Cutscene::Actor::Action*>::At

// From src/Conversation/0x007CEE60_DoubleArray_Resize.cpp
// FUNCTION: 0x007CEE60
template <> void FixedArray<double>::Resize(unsigned int n)
{
    if (n > 0)
    {
        double *dst = new double[n]();
        unsigned int m = (n < count) ? n : count;
        for (unsigned int i = 0; i < m; ++i)
        {
            dst[i] = static_cast<double *>(data)[i];
        }
        ECMemory::Free(data);
        data = dst;
        count = n;
    }
    else
    {
        ((Core::PointerArray *)this)->Free();
    }
}

// The string array's destructor (a jump to Clear), emitted out of line.
// FUNCTION: 0x007CEFB0 WStringArray::~WStringArray

// From src/Conversation/0x007CF2D0_EC_Cutscene_Curve_GetVertexCount.cpp
// FUNCTION: 0x007CF2D0
int EC::Cutscene::Curve::GetVertexCount()
{
    if (vertices.elements != 0)
    {
        return *vertices.elements;
    }
    return 0;
}

// FUNCTION: 0x007CF2E0
bool CutscenePlayer::SeekToNextSkipMarker()
{
    for (unsigned i = 0; i < skipMarkers.size(); ++i)
    {
        if (skipMarkers[i] > accumulator)
        {
            jumpTarget = skipMarkers[i];
            return true;
        }
    }
    if (SoundManager::Get()->music)
        SoundManager::Get()->music->ReturnToMainIfFlagged();
    return false;
}

// FUNCTION: 0x007CF390
void CutscenePlayer::BindObject(CCObject *object)
{
    Conversation *c = conversation;
    if (c != 0)
    {
        unsigned int objectId = object->CGameObject_data.Get();
        c->BindParticipant(objectId);
        return;
    }
    Conversation::BindObjectForScene(object);
}

// FUNCTION: 0x007CF3D0
void CutscenePlayer::UnbindObject(void *obj)
{
    Conversation *conv = conversation;
    if (conv != 0)
    {
        unsigned int objectId =
            ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification> *)((char *)obj + 4))
                ->Get();
        conv->MarkParticipantForRemoval(objectId);
        return;
    }
    Conversation::ReleaseObjectFromScene(static_cast<CCObject *>(obj));
}

// FUNCTION: 0x007CF410
AnimBase *EC::Cutscene::Actor::GetEntity()
{
    AnimBase *result = 0;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *m = GetMappedCreature();
            if (m != 0)
                result = m->GetAnimation();
        }
    }
    else if (assembledEntity != 0)
    {
        result = assembledEntity;
    }
    return result;
}

// FUNCTION: 0x007CF450
void EC::Cutscene::Actor::SetModelPlace(Math::Vector4f *arg, unsigned char storeBase)
{
    SetModelPlaceImpl(arg, this, storeBase);
}

// FUNCTION: 0x007CF640
float *EC::Cutscene::Actor::GetStageLocalPosition(float *out)
{
    const Math::Vector4f *st = &player->stagePosition;
    Quaternion inv;
    const Math::Vector4f *pos = &static_cast<const Math::Vector4f &>(GetPosition());
    Math::Vector4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(pos->v, _mm_load_ps(&st->x)));
    Quaternion::RotateVector((Vector3 *)out, player->stageOrientation.Conjugate(&inv), (const Vector3 *)&diff);
    return out;
}

// FUNCTION: 0x007CF6B0
void EC::Cutscene::Actor::SetStageLocalOrientation(const Quaternion &orientation, bool storeBase)
{
    Quaternion product;
    SetOrientation(*Quaternion::Multiply(&product, player->stageOrientation, orientation), storeBase);
}

// FUNCTION: 0x007CF6F0
Quaternion EC::Cutscene::Actor::GetStageLocalOrientation()
{
    Quaternion local_20;
    Quaternion out;
    Quaternion inv;
    Quaternion::Multiply(&out, *player->stageOrientation.Conjugate(&inv),
                         *static_cast<Quaternion *>(GetOrientation(&local_20)));
    return out;
}

// FUNCTION: 0x007CF730
LookAt *EC::Cutscene::Actor::GetLookAt()
{
    if (mappedCreatureId == 0xffffffff && assembledEntity == 0)
    {
        return 0;
    }
    CCCreature *c = GetMappedCreature();
    if (c != 0)
    {
        return c->GetLookAt();
    }
    if (lookAt == 0)
    {
        lookAt = new LookAt(static_cast<AnimBase *>(GetEntity()));
    }
    return lookAt;
}

// FUNCTION: 0x007CF800
void EC::Cutscene::Actor::SetClothPhysics(bool enable)
{
    AnimBase *entity = GetEntity();
    if (entity)
    {
        entity->ForwardModel134(enable);
        return;
    }
    if (model)
    {
        model->SetClothSimulationEnabled(enable);
    }
}

// FUNCTION: 0x007CF840
void EC::Cutscene::Actor::ActionSpeakLine::Update(float dt, float tLocal)
{
    if (tLocal < 0.001 && tLocal - dt <= 0.0 && !actor->player->seekMode)
    {
        if (!playbackAttempted)
        {
            playbackAttempted = 1;
            if (voiceEvent && actor->player->area)
            {
                Math::Vector4f pos = actor->GetPosition();
                ECBase::ECString reverb;
                actor->player->area->GetReverbPresetAtPoint(&pos.x, &reverb);
                voiceEvent->SetReverbPresetName(reverb);
            }
            if (!facialAnimSetName.empty() && !facialAnimGroupName.empty() && !isTextOnly &&
                FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName))
            {
                FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
                if (p)
                {
                    SoundEventInstance *sound =
                        EclipseGame::Get() && static_cast<unsigned char>(EclipseGame::Get()->IsCapturingMovie())
                            ? 0
                            : voiceEvent;
                    if (p->PlayAnimation(&facialAnimSetName, &facialAnimGroupName, sound, unk68, false))
                        isSpeaking = true;
                }
            }
            if (!isSpeaking)
            {
                if (voiceEvent)
                {
                    voiceEvent->Set3DPosition(
                        const_cast<Math::Vector4f *>(&static_cast<const Math::Vector4f &>(actor->GetPosition())));
                    voiceEvent->SetOrientationFromQuat(static_cast<float *>(actor->GetOrientation(
                        const_cast<Quaternion *>(&static_cast<const Quaternion &>(Quaternion())))));
                    if (!voiceEvent->IsPlaying(true) && voiceEvent->Start(0, false))
                        isSpeaking = true;
                }
            }
            if (isSpeaking)
                ++actor->player->speakingLines;
            if (actor->player->state == 3 && g_clientExoApp)
            {
                ECBase::ECString line(*text.GetText());
                CCObject *obj = actor->boundPlaceableId != -1 ? g_clientExoApp->GetObjectById(actor->boundPlaceableId)
                                                              : actor->GetMappedCreature();
                GameModeController *controller = g_clientExoApp->gameModeController;
                if (controller->GetGameMode() == 5)
                {
                    GameModeCutscene *mode = static_cast<GameModeCutscene *>(controller->modes[5]);
                    mode->SetSubtitle(line, isSpeaking);
                }
                else if (controller->GetGameMode() == 4)
                {
                    GameModeDialog *mode = static_cast<GameModeDialog *>(controller->modes[4]);
                    mode->SetNPCLine(line, isSpeaking);
                }
                if (IsLogSuppressed())
                {
                    const wchar_t *tag;
                    if (!obj)
                        tag = L"";
                    else
                        tag = obj->tagText.c_str();
                    ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\ccutscene.cpp", 0x2555, 0x2b,
                               L"RESREF: %ls STATEMENT (%ls): %ls", actor->player->name.c_str(), tag,
                               text.GetText()->c_str());
                }
            }
        }
    }
    else if (actor->player->state == 5 && actor->player->seekMode && !facialAnimSetName.empty() &&
             !facialAnimGroupName.empty() && !isTextOnly &&
             FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName))
    {
        FacialAnimation::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
        if (p)
            p->SeekAnimation(&facialAnimSetName, &facialAnimGroupName, static_cast<double>(tLocal), unk68);
    }
    if (isSpeaking)
    {
        if (voiceEvent && voiceEvent->IsPlaying(true))
        {
            voiceWasPlaying = 1;
        }
        else
        {
            FacialAnimation::FacialAnimationPlayer *player;
            if (voiceWasPlaying || (player = actor->GetFacialAnimationPlayer()) == 0 || !player->IsPlaying())
            {
                --actor->player->speakingLines;
                isSpeaking = false;
                if (actor->player->state == 3 && g_clientExoApp)
                {
                    GameModeController *controller = g_clientExoApp->gameModeController;
                    if (controller->GetGameMode() == 5)
                    {
                        GameModeCutscene *mode = static_cast<GameModeCutscene *>(controller->modes[5]);
                        mode->ClearSubtitle(*text.GetText());
                    }
                    else if (controller->GetGameMode() == 4)
                    {
                        static_cast<GameModeDialog *>(controller->modes[4])->InvokeConversationOnNPCLineFinished();
                    }
                }
            }
        }
    }
}

// From
// src/Conversation/0x007CFC90_EC_Cutscene_Actor_ActionTogglePhysics_Update.cpp
// FUNCTION: 0x007CFC90
void EC::Cutscene::Actor::ActionTogglePhysics::Update(float dt, float tLocal)
{
    this->actor->SetClothPhysics(this->field_0x28);
}

// From src/Conversation/0x007CFCA0_EC_Cutscene_Actor_ActionSetGore_Update.cpp
// FUNCTION: 0x007CFCA0
void EC::Cutscene::Actor::ActionSetGore::Update(float dt, float tLocal)
{
    CCCreature *creature = (CCCreature *)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(unk28);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    void *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(static_cast<AnimBaseWield *>(entity), unk28);
    }
}

// From src/Conversation/0x007CFD00_EC_Cutscene_Actor_ActionSetGore_Reset.cpp
// FUNCTION: 0x007CFD00
void EC::Cutscene::Actor::ActionSetGore::Reset()
{
    CCCreature *creature = (CCCreature *)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0)
    {
        creature->appearance->SetGore(0.0f);
        creature->ApplyGoreLevel(creature->appearance);
        return;
    }
    void *entity = actor->GetEntity();
    if (entity != 0)
    {
        SetModelGoreThreshold(static_cast<AnimBaseWield *>(entity), 0.0f);
    }
}

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&this->actor->travelSlope));
    this->actor->SetStageLocalOrientation(Quaternion::FromYawPitchRoll(angle, 0.0f, 0.0f), 1);
}

// From
// src/Conversation/0x007CFDB0_EC_Cutscene_Actor_ActionDrawWeapon_AttachSlot.cpp
// FUNCTION: 0x007CFDB0
void EC::Cutscene::Actor::ActionDrawWeapon::AttachSlot(unsigned int slot, unsigned int columnHash)
{
    unsigned int local8;
    AnimBaseWield *w = 0;
    AnimBase *inptr = static_cast<AnimBase *>(actor->GetEntity());
    if (inptr != 0 && (inptr->flags & 2) != 0)
    {
        w = dynamic_cast<AnimBaseWield *>(inptr);
        if (w != 0)
        {
            CAppearance *app = actor->GetAppearanceRecord();
            if (app != 0)
            {
                unsigned int base = app->GetSlotBaseItem((unsigned char)slot);
                local8 = 0xffffffff;
                bool ok = g_rules->GetInt(6, base, columnHash, (int *)&local8);
                if (ok)
                {
                    unsigned char gender = app->gender;
                    unsigned short appType = app->appearanceType;
                    unsigned int base0 = app->GetSlotBaseItem(0);
                    w->AttachWeaponToNode(slot & 0xff, local8, appType, gender, base0, base);
                }
            }
        }
    }
}

// FUNCTION: 0x007CFE70
const wchar_t *Clip::EventKey::GetString()
{
    Gff4::TemplateView view;
    const wchar_t *defaultValue = 0;
    void *field = GetTemplateView(&view)->GetFieldByIndex(3);
    return static_cast<const wchar_t *>(ReadStringPtr(field, &defaultValue));
}

// From src/Conversation/0x007D02C0_EC_Cutscene_Curve_GetVertexTime.cpp
// FUNCTION: 0x007D02C0
float EC::Cutscene::Curve::GetVertexTime(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    Gff4::TemplateView buf2;
    Gff4::StructReader *reader = vertices.GetStructElement(buf1, index);
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf2))->FindFieldById(0x14fa);
    return reader->ReadFloat(field, &value);
}

// From src/Conversation/0x007D0310_EC_Cutscene_Curve_GetVertexValue.cpp
// FUNCTION: 0x007D0310
float EC::Cutscene::Curve::GetVertexValue(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    Gff4::TemplateView buf2;
    Gff4::StructReader *reader = vertices.GetStructElement(buf1, index);
    void *field = reader->GetTemplateView(&buf2)->FindFieldById(0x14fb);
    return reader->ReadFloat(field, &value);
}

// FUNCTION: 0x007D0360
EC::Cutscene::Actor *CutscenePlayer::FindActorJumpedToPlaceAt(const ECBase::ECString &tag, float time)
{
    float best = 0.0f;
    EC::Cutscene::Actor *result = 0;
    for (unsigned i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *actor = actors[i];
        if (actor)
        {
            for (unsigned j = 0; j < actor->actions.size(); ++j)
            {
                EC::Cutscene::Actor::Action *action = actor->actions[j];
                if (action->type == 0x19 && ((ECBase::ECString *)(action + 1))->operator==(tag) &&
                    time >= action->start && action->stop >= best)
                {
                    best = action->stop;
                    result = actor;
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x007D0470
EC::Cutscene::Actor *CutscenePlayer::FindActorById(int id)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->actorId == id)
            return actors[i];
    }
    return 0;
}

// FUNCTION: 0x007D0510
EC::Cutscene::Actor *CutscenePlayer::FindActorByTag(const ECBase::ECString &tag)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->name == tag)
            return actors[i];
    }
    return 0;
}

// FUNCTION: 0x007D05B0
bool CutscenePlayer::IsObjectBound(unsigned int objectId)
{
    unsigned int count = bindRecords.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const BindRecord *record = (const BindRecord *)bindRecords.GetOrDefault(i);
        if (record->objectId == objectId)
            return true;
    }
    return false;
}

// FUNCTION: 0x007D0640
Graphics::IBaseObject *EC::Cutscene::Actor::GetModelHandle()
{
    AnimBase *entity = GetEntity();
    if (entity != 0)
    {
        return entity->modelLods->currentModel;
    }
    return model;
}

// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Math::Vector4f *localPosition, int flag)
{
    CutscenePlayer *p = player;
    Math::Vector4f tmp;
    Math::Vector4f *r = (Math::Vector4f *)Quaternion::RotateVector((Vector3 *)&tmp, &p->stageOrientation,
                                                                   (const Vector3 *)localPosition);
    Math::Vector4f out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}

// FUNCTION: 0x007D06C0
void EC::Cutscene::Actor::UpdateRoom()
{
    if (player->area == 0)
    {
        return;
    }
    AnimBase *entity = GetEntity();
    Graphics::IBaseObject *mh = GetModelHandle();
    if (entity == 0 && mh == 0)
    {
        return;
    }
    CCArea *area = player->area;
    int r = area->RoomAt(const_cast<Math::Vector4f *>(&static_cast<const Math::Vector4f &>(GetPosition())));
    if (entity != 0)
    {
        entity->ForwardModel37(r);
    }
    else if (mh != 0)
    {
        mh->SetRoom((void *)r);
    }
    if (r != 0)
    {
        room = ((CRoom *)r)->roomId;
    }
}

// FUNCTION: 0x007D0750
void EC::Cutscene::Actor::ReleaseModelHandle()
{
    if (mappedCreatureId != 0xffffffff || assembledEntity != 0)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
        {
            GraphicsStructures::Object *m = static_cast<GraphicsStructures::Object *>(h);
            if (m != 0)
            {
                ResetModel();
                m->UpdateAnimationNow();
                m->UpdateTransforms(0);
                movedThisStep = false;
            }
        }
    }
}

// FUNCTION: 0x007D07A0
void EC::Cutscene::Actor::GetModelPlacement(float *position, float *rotation, float *third, bool resetFirst)
{
    if (resetFirst)
    {
        ReleaseModelHandle();
    }
    LookAt *cfg = GetLookAt();
    char r = (char)LookAt::GetModelEyePlacement(cfg, GetModelHandle(), (Quaternion *)position, (Quaternion *)rotation,
                                                (Quaternion *)third, 0);
    if (r == 0)
    {
        if (position != 0)
        {
            *(__m128 *)position = GetPosition().v;
        }
        if (rotation != 0)
        {
            __declspec(align(16)) float tmp[4];
            float *p = (float *)GetOrientation(tmp);
            rotation[0] = p[0];
            rotation[1] = p[1];
            rotation[2] = p[2];
            rotation[3] = p[3];
        }
        if (third != 0)
        {
            const float *p = (const float *)Math::VectorUA4f::UnitW();
            third[0] = p[0];
            third[1] = p[1];
            third[2] = p[2];
            third[3] = p[3];
        }
    }
}

// FUNCTION: 0x007D0850
void EC::Cutscene::Actor::RealignOrientation(float time)
{
    static float s_toleranceDegrees = 10.0f;
    LookAt *lk = GetLookAt();
    if (lk == 0)
    {
        return;
    }
    bool bVar1 = false;
    bool local4c = false;
    if (realignForced || (time >= nextRealignTime && player->periodicRealignment))
    {
        bVar1 = true;
        local4c = true;
        nextRealignTime = (float)(nextRealignTime + 1.0);
    }
    if (movedThisStep && !bVar1)
    {
        realignWanted = false;
    }
    RealignPose p;
    p.f8 = 0.0f;
    p.f9 = 0.0f;
    p.f10 = 0.0f;
    p.f0 = 0.0f;
    p.f1 = 0.0f;
    p.f2 = 0.0f;
    p.f3 = 1.0f;
    p.f7 = 1.0f;
    float *third = realignWanted ? &p.f4 : 0;
    p.f4 = 0.0f;
    p.f5 = 0.0f;
    p.f6 = 0.0f;
    GetModelPlacement(&p.f8, &p.f0, third, local4c);
    if (third != 0)
    {
        if (!realignSkipsToleranceTest && !realigned)
        {
            float d = Math::VectorUA4f::Dot4(third, &lk->eyeOffsetRotation.x);
            double absd = RoundFloat((float)fabs(d));
            float half = (float)(s_toleranceDegrees * 0.017453279346227646 * 0.5);
            float c = (float)cos((double)half);
            if ((double)c < absd)
            {
                third = 0;
            }
        }
    }
    realigned = third != 0;
    lk->SetEyePlacement(&p.f8, &p.f0, third);
}

// From src/Conversation/0x007D09C0_EC_Cutscene_Actor_HasHeadtrackingAction.cpp
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid)
    {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i)
        {
            if (actions[i]->type == 0x1c)
                hasHeadtrackingAction = true;
        }
        if (player->state == 3)
            headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}

// From src/Conversation/0x007D0A50_EC_Cutscene_Actor_HasRealignContAt.cpp
// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time)
{
    unsigned int i = 0;
    for (;;)
    {
        if (i >= actions.size())
            return false;
        if (actions[i]->type == 0x1c)
        {
            ActionHeadtracking *action = static_cast<ActionHeadtracking *>(actions[i]);
            if (action->field_0x31 && action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}

// From src/Conversation/0x007D0B20_EC_Cutscene_Actor_StopActions.cpp
// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0;
    while (i < actions.size())
    {
        actions[i]->Stop();
        ++i;
    }
}

// FUNCTION: 0x007D0B80
void EC::Cutscene::Actor::SetLightRadius(float radius)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            if (p->vf10() == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetRadius(radius);
        }
    }
}

// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float *rgba)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            if (p->vf10() == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetColor(rgba);
        }
    }
}

// FUNCTION: 0x007D0C80
void EC::Cutscene::Actor::SetLightIntensity(float intensity)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            if (p->vf10() == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetIntensity(intensity);
        }
    }
}

// From
// src/Conversation/0x007D0D00_EC_Cutscene_Actor_ActionHeadtracking_Update.cpp
// FUNCTION: 0x007D0D00
void EC::Cutscene::Actor::ActionHeadtracking::Update(float dt, float tLocal)
{
    LookAt *lookAt = actor->GetLookAt();
    if (lookAt == 0)
    {
        return;
    }
    Actor *other = actor->player->FindActorById(field_0x28);
    if (other == actor)
    {
        other = 0;
    }
    EC::Cutscene::Slot slot;
    EC::Cutscene::PosBuf buf;
    slot.b = false;
    if (firstFrame)
    {
        lookAt->Enable();
        lookAt->SetTurnSpeedMultiplier(field_0x2C);
        if (other == 0)
        {
            lookAt->SetNeutralOffset(0.0f, 0.0f);
            lookAt->SetTargetPosition(0, 0);
        }
        if (field_0x30)
        {
            actor->realignWanted = 1;
            actor->realignSkipsToleranceTest = 1;
            actor->realignForced = 1;
            buf.v.x = start + tLocal;
            actor->RealignOrientation(buf.v.x);
        }
    }
    if (other != 0)
    {
        if (tLocal >= other->nextRealignTime && other->player->periodicRealignment != 0)
        {
            slot.b = true;
            other->nextRealignTime = other->nextRealignTime + 1.0;
        }
        buf.v.x = 0.0f;
        buf.v.y = 0.0f;
        buf.z = 0.0f;
        other->GetModelPlacement(&buf.v.x, 0, 0, slot.b);
        lookAt->SetTargetPosition(1, &buf);
    }
    else
    {
        lookAt->SetTargetPosition(0, 0);
    }
    slot.f = 1.0f / actor->player->fps;
    buf.d = tLocal;
    while (slot.f + field_0x34 <= buf.d)
    {
        CutscenePlayer *p = actor->player;
        if (p->seekMode != 0 && p->periodicRealignment == 0)
        {
            slot.f = tLocal - field_0x34;
        }
        field_0x34 = field_0x34 + slot.f;
        lookAt->Apply(slot.f, false);
        actor->movedThisStep = 1;
    }
}

// FUNCTION: 0x007D0ED0
void EC::Cutscene::Actor::ActionShake::Update(float dt, float tLocal)
{
    float span = stop - start;
    if (tLocal <= span)
    {
        if (shakeType == 1 || shakeType == 2)
        {
            Math::Vector4f delta;
            delta.x = 0.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
            if (noiseTables.size() >= 3)
            {
                int idx = (int)(tLocal / 0.009999999776482582);
                Sample(delta, noiseTables[0], noiseTables[1], noiseTables[2], idx);
                Quaternion t1;
                Quaternion t3;
                if (shakeType == 1)
                {
                    actor->SetStageLocalOrientation(
                        *Quaternion::Multiply(&t3, actor->GetStageLocalOrientation(),
                                              *new (&t1)
                                                  Quaternion(Quaternion::FromYawPitchRoll(delta.x, delta.y, delta.z))),
                        0);
                    CutscenePlayer *pl = actor->player;
                    Conversation *conv = pl->conversation;
                    if (conv != 0 && pl->cameraActor == actor)
                    {
                        AddOffset((Math::Vector4f *)&conv->cameraTurnOffset, delta.v);
                    }
                }
                else if (shakeType == 2)
                {
                    Math::Vector4f *pos = (Math::Vector4f *)actor->GetStageLocalPosition((float *)&t3);
                    *(__m128 *)&t1 = _mm_add_ps(pos->v, delta.v);
                    actor->SetStagePlace((const Math::Vector4f *)&t1, 0);
                }
            }
        }
    }
}

// FUNCTION: 0x007D10B0
void EC::Cutscene::Actor::ActionPlayAnimation::UndoAppliedGad()
{
    if (appliesGad != 0 && blendsGad == 0 && extendsGadAtEnd == 0)
    {
        Quad local30;
        {
            Quad local40;
            float *pfVar1 = actor->GetStageLocalPosition((float *)&local30);
            *(__m128 *)&local40 = _mm_sub_ps(*(__m128 *)pfVar1, gad.v);
            actor->SetStagePlace((const Math::Vector4f *)&local40, 0);
        }
        Quaternion product;
        actor->SetStageLocalOrientation(*Quaternion::Multiply(&product, actor->GetStageLocalOrientation(),
                                                              *appliedGadRotation.Conjugate((Quaternion *)&local30)),
                                        false);
        ResetAppliedGad();
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D1150
void Actor::ActionLinkToActor::Unlink()
{
    Actor *target = (Actor *)actor->player->FindActorById(actorId);
    if (target != 0)
    {
        Graphics::IBaseObject *self = actor->GetModelHandle();
        Graphics::IBaseObject *other = target->GetModelHandle();
        GraphicsStructures::ObjectNode *r = 0;
        if (other != 0 && other->AsAnimatable() != 0)
        {
            if (name.empty())
            {
                r = (GraphicsStructures::ObjectNode *)other->AsAnimatable()->slot26();
            }
            else
            {
                r = other->AsAnimatable()->FindNodeByName(&name);
            }
        }
        if (self != 0 && r != 0)
        {
            self->DetachFromNode(r);
        }
    }
}

} // namespace Cutscene

} // namespace EC

// From
// src/Conversation/0x007D11E0_EC_Cutscene_Actor_ActionMakeActiveCamera_Update.cpp
// FUNCTION: 0x007D11E0
void EC::Cutscene::Actor::ActionMakeActiveCamera::Update(float dt, float tLocal)
{
    if (this->field_0x28 != -1)
    {
        this->actor->player->cameraActor = this->actor->player->FindActorById(this->field_0x28);
    }
}

// From
// src/Conversation/0x007D1210_EC_Cutscene_Actor_ActionDrawWeapon_Update.cpp
// FUNCTION: 0x007D1210
void EC::Cutscene::Actor::ActionDrawWeapon::Update(float dt, float tLocal)
{
    if (unk28)
    {
        AttachSlot(3, 0x48859b70);
    }
    else
    {
        AttachSlot(3, 0x7083f7d4);
    }
    if (unk29)
    {
        AttachSlot(4, 0x9cc4a4af);
    }
    else
    {
        AttachSlot(4, 0xa4c2c80b);
    }
}

// From src/Conversation/0x007D1260_EC_Cutscene_Actor_ActionDrawWeapon_Reset.cpp
// FUNCTION: 0x007D1260
void EC::Cutscene::Actor::ActionDrawWeapon::Reset()
{
    AttachSlot(3, 0x7083f7d4);
    AttachSlot(4, 0xa4c2c80b);
}

// From
// src/Conversation/0x007D1280_EC_Cutscene_Actor_ActionAutoAdjustHeight_Update.cpp
// FUNCTION: 0x007D1280
void EC::Cutscene::Actor::ActionAutoAdjustHeight::Update(float dt, float tLocal)
{
    Math::Vector4f tmp;
    float *p = this->actor->GetStageLocalPosition(&tmp.x);
    Math::Vector4f r;
    _mm_store_ps(&r.x, _mm_add_ps(*(__m128 *)&this->data.field_0x30, *(__m128 *)p));
    this->actor->SetStagePlace(&r, 0);
}

// From src/Conversation/0x007D18A0_Stage_GetPlaceCount.cpp
// FUNCTION: 0x007D18A0
unsigned int Stage::GetPlaceCount()
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    Gff4::Field *field = (Gff4::Field *)local20.GetTemplateView(&local10)->FindFieldById(0x2af8);
    Gff4::ListReader list = GetList(local20, field);
    if (list.first != 0)
        return *list.first;
    return 0;
}

// From src/Conversation/0x007D1900_Stage_GetPlaceAt.cpp
// FUNCTION: 0x007D1900
Gff4::StructReader Stage::GetPlaceAt(unsigned int index)
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    void *field = ((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2af8);
    if (field == 0 || (iVar1 = *(int *)(local20.dataPtr + ((Gff4::Field *)field)->offset)) == -1)
    {
        local30.listAddress = 0;
        local30.imageAddress = 0;
        local30.imageSize = 0;
        local30.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = local20.image;
        int p = (int)img + img->dataBase;
        p += iVar1;
        local30.listAddress = p;
        local30.imageAddress = (unsigned int)img;
        local30.imageSize = local20.imageSize;
        local30.elementType = flags;
    }
    return local30.GetStructElement(index);
}

// From src/Conversation/0x007D19A0_Stage_FindPlaceByTag.cpp
// FUNCTION: 0x007D19A0
void Stage::FindPlaceByTag(void *out, const wchar_t *tag)
{
    Gff4::ListReader list;
    Gff4::TemplateView tmp;
    {
        Gff4::StructReader root;
        Gff4::ImageView *view = (Gff4::ImageView *)this;
        view->GetRootStructReader(&root);
        void *field = root.GetTemplateView(&tmp)->FindFieldById(0x2af8);
        int iVar1 = 0;
        if (field == 0 || (iVar1 = *(int *)(root.dataPtr + ((Gff4::Field *)field)->offset)) == -1)
        {
            list.listAddress = 0;
            list.imageAddress = 0;
            list.imageSize = 0;
            list.elementType = 0xffffffff;
        }
        else
        {
            unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
            Gff4::ImageHeader *img = root.image;
            int p = (int)img + img->dataBase;
            p += iVar1;
            list.listAddress = p;
            list.imageAddress = (unsigned int)img;
            list.imageSize = root.imageSize;
            list.elementType = flags;
        }
    }
    unsigned int count = list.listAddress ? *(unsigned int *)list.listAddress : 0;

    unsigned int i = 0;
    if (count > 0)
    {
        void *def = "";
        do
        {
            Gff4::StructReader reader = list.GetStructElement(i);
            void *f1 = reader.GetTemplateView(&tmp)->FindFieldById(1);
            const wchar_t *pa = (const wchar_t *)reader.ReadStringPtr(f1, &def);
            if (wcscmp(pa, tag) == 0)
            {
                *(Gff4::StructReader *)out = reader;
                return;
            }
            i = i + 1;
        } while (i < count);
    }
    Gff4::StructReader *result = (Gff4::StructReader *)out;
    result->image = 0;
    result->imageSize = 0;
    result->dataPtr = 0;
}

// From src/Conversation/0x007D1AF0_Stage_GetCameraCount.cpp
// FUNCTION: 0x007D1AF0
unsigned int Stage::GetCameraCount()
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    Gff4::Field *field = local20.GetTemplateView(&local10)->FindFieldById(0x2af9);
    Gff4::ListReader list = GetList(&local20, field);
    return list.first != 0 ? *list.first : 0;
}

// From src/Conversation/0x007D1B50_Stage_GetCameraAt.cpp
// FUNCTION: 0x007D1B50
Gff4::StructReader Stage::GetCameraAt(unsigned int index)
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    void *field = ((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2af9);
    if (field == 0 || (iVar1 = *(int *)(local20.dataPtr + ((Gff4::Field *)field)->offset)) == -1)
    {
        local30.listAddress = 0;
        local30.imageAddress = 0;
        local30.imageSize = 0;
        local30.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = local20.image;
        int p = (int)img + img->dataBase;
        p += iVar1;
        local30.listAddress = p;
        local30.imageAddress = (unsigned int)img;
        local30.imageSize = local20.imageSize;
        local30.elementType = flags;
    }
    return local30.GetStructElement(index);
}

// From src/Conversation/0x007D1BF0_Stage_FindCameraByTag.cpp
// FUNCTION: 0x007D1BF0
void Stage::FindCameraByTag(void *out, const wchar_t *tag)
{
    Gff4::ListReader local30;
    Gff4::TemplateView local10;
    unsigned int count;
    unsigned int idx;
    {
        Gff4::StructReader root;
        Gff4::ImageView *view = (Gff4::ImageView *)this;
        view->GetRootStructReader(&root);
        void *field = root.GetTemplateView(&local10)->FindFieldById(0x2af9);
        int off = 0;
        if (field == 0 || (off = *(int *)(root.dataPtr + ((Gff4::Field *)field)->offset)) == -1)
        {
            local30.listAddress = 0;
            local30.imageAddress = 0;
            local30.imageSize = 0;
            local30.elementType = 0xffffffff;
        }
        else
        {
            unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
            Gff4::ImageHeader *img = root.image;
            int p = (int)img + img->dataBase;
            p += off;
            local30.listAddress = p;
            local30.imageAddress = (unsigned int)img;
            local30.imageSize = root.imageSize;
            local30.elementType = flags;
        }
    }
    count = local30.listAddress ? *(unsigned int *)local30.listAddress : 0;
    idx = 0;
    if (idx < count)
    {
        void *def = "";
        do
        {
            Gff4::StructReader local20 = local30.GetStructElement(idx);
            void *fld = local20.GetTemplateView(&local10)->FindFieldById(1);
            const wchar_t *a = (const wchar_t *)local20.ReadStringPtr(fld, &def);
            int r = wcscmp(a, tag);
            if (r == 0)
            {
                *(Gff4::StructReader *)out = local20;
                return;
            }
            ++idx;
        } while (idx < count);
    }
    unsigned int *o = (unsigned int *)out;
    o[0] = 0;
    o[1] = 0;
    o[3] = 0;
}

// From src/Conversation/0x007D1D40_Stage_GetPlacePose.cpp
// FUNCTION: 0x007D1D40
char Stage::GetPlacePose(void *tag, float *position, float *orientation)
{
    Gff4::StructReader local;
    int tmp[4];
    Math::Vector4f def;
    Math::Vector4f outv;
    FindPlaceByTag(&local, static_cast<const ECBase::ECString *>(tag)->c_str());
    if (local.dataPtr != 0)
    {
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        local.ReadFloatVector3(&outv, ((Gff4::TemplateView *)local.GetTemplateView(tmp))->FindFieldById(4), &def.x);
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 1.0f;
        *(__m128 *)position = *(__m128 *)&outv;
        float *p = (float *)local.ReadFloatVector4ById(tmp, 5, (void *)&def);
        orientation[0] = p[0];
        orientation[1] = p[1];
        orientation[2] = p[2];
        orientation[3] = p[3];
        return 1;
    }
    return 0;
}

static __forceinline float CameraFloat(Gff4::StructReader &camera, unsigned id, const float &fallback)
{
    Gff4::Field *field = camera.GetTemplateView().FindFieldById(id);
    return camera.ReadFloat(field, const_cast<float *>(&fallback));
}

static __forceinline unsigned char CameraByte(Gff4::StructReader &camera, unsigned id, const unsigned char &fallback)
{
    Gff4::Field *field = camera.GetTemplateView().FindFieldById(id);
    return camera.ReadByte(field, const_cast<unsigned char *>(&fallback));
}

// FUNCTION: 0x007D1E10
ECBase::ECString Stage::GetPlaceDefaultCamera(const ECBase::ECString &placeTag)
{
    Gff4::StructReader local;
    Gff4::TemplateView tmp;
    FindPlaceByTag(&local, placeTag.c_str());
    if (local.dataPtr != 0)
    {
        void *def = (void *)"";
        void *field = ((Gff4::TemplateView *)local.GetTemplateView(&tmp))->FindFieldById(0x2afc);
        const wchar_t *s = (const wchar_t *)local.ReadStringPtr(field, &def);
        return ECBase::ECString(s);
    }
    return ECBase::ECString(L"");
}

// From src/Conversation/0x00A3C530_CutsceneShake_MakeNoise.cpp
void CutsceneShake_FillRandom(float *, int);

void CutsceneShake_GaussianSmooth(int, int, float *, float *);

void CutsceneShake_MakeOctaveNoise(unsigned int, float, bool, float, int, float, float *, int);

__declspec(align(16)) struct BoundsVec4
{
    float x, y, z, w;
};

struct BoundsVec4u
{
    float x, y, z, w;
    __forceinline BoundsVec4u()
    {
    }
    __forceinline BoundsVec4u(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
};

// FUNCTION: 0x007D1EA0
bool Stage::GetCameraPose(const ECBase::ECString &tag, Math::Vector4f &position, Quaternion &orientation, float &fov,
                          ECBase::ECString &firstTag, ECBase::ECString &secondTag,
                          ECBase::ECDynArray<ECBase::ECString> &lookList, unsigned &lookType)
{
    Gff4::StructReader camera;
    FindCameraByTag(&camera, tag.c_str());
    if (camera.dataPtr)
    {
        Math::Vector4f fallback;
        {
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            Math::Vector4f value;
            camera.ReadFloatVector3(&value, camera.GetTemplateView().FindFieldById(4), &fallback.x);
            position.v = value.v;
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            fallback.w = 1.0f;
            Quaternion ori;
            orientation = *static_cast<Quaternion *>(camera.ReadFloatVector4ById(&ori, 5, &fallback));
        }
        fov = CameraFloat(camera, 0x2afb, 0.0f);
        lookType = CameraByte(camera, 0x2b01, 0);
        firstTag = camera.ReadWStringById(0x2afe, ECBase::ECString());
        secondTag = camera.ReadWStringById(0x2aff, ECBase::ECString());
        ECBase::ECString names = camera.ReadWStringById(0x2b00, ECBase::ECString());
        names.Split(L" ", &lookList);
        return true;
    }
    return false;
}

class CCArea;

class Conversation;

namespace Gff4
{
class StructReader;

}

namespace Graphics
{
class ISceneInstance;

}

namespace EC
{
namespace Cutscene
{
class Curve;

}

} // namespace EC

// Initialize the position components without changing the homogeneous
// component.
__forceinline float InitializePosition(Math::Vector4f &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
    return 0;
}

static __forceinline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.block = 0;
    actions.imageSize = 0;
}

struct GffImageSpan
{
    unsigned int *data;
    unsigned int size;
};

__forceinline bool ValidImage(const GffImageSpan &image)
{
    return image.data && image.size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456;
}

// FUNCTION: 0x007D2170
char Stage::GetBounds(float *stagePosition, const Quaternion *stageOrientation, float *outMin, float *outMax)
{
    unsigned placeCount = GetPlaceCount();
    unsigned cameraCount = GetCameraCount();
    if (placeCount + cameraCount < 1)
        return 0;

    outMin[0] = 65505.0f;
    outMin[1] = 65505.0f;
    outMin[2] = 65505.0f;
    outMax[0] = -65505.0f;
    outMax[1] = -65505.0f;
    outMax[2] = -65505.0f;

    unsigned i = 0;
    if (placeCount > 0)
    {
        do
        {
            BoundsVec4u def(0.0f, 0.0f, 0.0f);
            BoundsVec4u vec;
            Gff4::StructReader *sr = &GetPlaceAt(i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4 *r =
                (BoundsVec4 *)Quaternion::RotateVector((Vector3 *)&rot, stageOrientation, (const Vector3 *)&vec);
            __m128 v = _mm_add_ps(*(__m128 *)r, *(__m128 *)stagePosition);
            *(__m128 *)outMin = _mm_min_ps(*(__m128 *)outMin, v);
            *(__m128 *)outMax = _mm_max_ps(*(__m128 *)outMax, v);
            ++i;
        } while (i < placeCount);
    }

    i = 0;
    if (cameraCount > 0)
    {
        do
        {
            BoundsVec4u def(0.0f, 0.0f, 0.0f);
            BoundsVec4u vec;
            Gff4::StructReader *sr = &GetCameraAt(i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4 *r =
                (BoundsVec4 *)Quaternion::RotateVector((Vector3 *)&rot, stageOrientation, (const Vector3 *)&vec);
            __m128 v = _mm_add_ps(*(__m128 *)stagePosition, *(__m128 *)r);
            *(__m128 *)outMin = _mm_min_ps(*(__m128 *)outMin, v);
            *(__m128 *)outMax = _mm_max_ps(*(__m128 *)outMax, v);
            ++i;
        } while (i < cameraCount);
    }

    outMin[0] = outMin[0] - 1.0f;
    outMin[1] = outMin[1] - 1.0f;
    outMin[2] = outMin[2] - 1.0f;
    outMax[0] = outMax[0] + 1.0f;
    outMax[1] = outMax[1] + 1.0f;
    outMax[2] = outMax[2] + 1.0f;
    return 1;
}

// From src/Conversation/0x007D2350_EC_Cutscene_Curve_Curve.cpp
// FUNCTION: 0x007D2350
EC::Cutscene::Curve::Curve(void *gff4Struct)
{
    Gff4::StructReader *reader = (Gff4::StructReader *)gff4Struct;
    float def = 0.0f;
    int a[4];
    Gff4::TemplateView b;
    void *f0 = ((Gff4::TemplateView *)reader->GetTemplateView(a))->FindFieldById(0x14e6);
    baseValue = reader->ReadFloat(f0, &def);
    reader->ReadList(a, ((Gff4::TemplateView *)reader->GetTemplateView(&b))->FindFieldById(0x14e7));
    vertices = *(Gff4::ListReader *)a;
    reader->ReadList(a, ((Gff4::TemplateView *)reader->GetTemplateView(&b))->FindFieldById(0x14e8));
    overrideValue = 0.0f;
    hasValueOverride = 0;
    transitions = *(Gff4::ListReader *)a;
}

// From src/Conversation/0x007D2440_EC_Cutscene_Curve_ValueAt.cpp
// FUNCTION: 0x007D2440
float EC::Cutscene::Curve::ValueAt(float time)
{
    unsigned char kind;
    struct
    {
        int third[4], second[4], first[4];
    } buffers;
    Gff4::StructReader local58;
    Gff4::StructReader local48;
    float points[4][2];
    union {
        double lo;
        float value;
    } scalar;
    if (hasValueOverride != 0)
    {
        return overrideValue;
    }
    if ((vertices.elements != 0 ? *vertices.elements : 0) == 0)
    {
        return baseValue;
    }
    {
        if ((scalar.lo = (double)time) <= GetVertexTime(0))
        {
            return GetVertexValue(0);
        }
        int count = (vertices.elements != 0) ? *vertices.elements : 0;
        if ((scalar.lo = (double)time) >= GetVertexTime(count - 1))
        {
            int last = (vertices.elements != 0) ? *vertices.elements : 0;
            return GetVertexValue(last - 1);
        }
        int index = 0;
        int i = 1;
        if (GetVertexCount() > 1)
        {
            scalar.lo = (double)time - 0.0001;
            do
            {
                float vt = GetVertexTime(i);
                if (scalar.lo < vt && vt < (double)time + 0.0001)
                {
                    return GetVertexValue(i);
                }
                if (time < vt)
                {
                    index = i - 1;
                    break;
                }
                ++i;
            } while (i < GetVertexCount());
        }
        kind = 0;
        Gff4::StructReader *s = transitions.GetStructElement(buffers.first, index);
        void *field = ((Gff4::TemplateView *)s->GetTemplateView(&local58))->FindFieldById(0x1504);
        unsigned char kind2 = s->ReadByte(field, &kind);
        switch (kind2)
        {
        case 0: {
            new (&local48)
                Gff4::StructReader(transitions.GetStructElement(buffers.second, index)->ReadStructById(0x1505));
            new (&local58)
                Gff4::StructReader(transitions.GetStructElement(buffers.third, index)->ReadStructById(0x1506));
            points[0][0] = GetVertexTime(index);
            points[0][1] = GetVertexValue(index);
            scalar.value = 0.0f;
            points[1][0] = local48.ReadFloatById(0x14fa, &scalar.value);
            scalar.value = 0.0f;
            points[1][1] = local48.ReadFloatById(0x14fb, &scalar.value);
            scalar.value = 0.0f;
            points[2][0] = local58.ReadFloatById(0x14fa, &scalar.value);
            scalar.value = 0.0f;
            points[2][1] = local58.ReadFloatById(0x14fb, &scalar.value);
            points[3][0] = GetVertexTime(index + 1);
            points[3][1] = GetVertexValue(index + 1);
            return Bezier::ValueAt(points, time);
        }
        case 1: {
            float t0v = GetVertexTime(index);
            float v0 = GetVertexValue(index);
            scalar.value = GetVertexTime(index + 1);
            float v1 = GetVertexValue(index + 1);
            double delta = (double)v1 - v0;
            volatile float &fraction = scalar.value;
            fraction = (time - t0v) / (scalar.value - t0v);
            scalar.value = (float)(v0 + fraction * delta);
            return scalar.value;
        }
        case 2: {
            return GetVertexValue(index);
        }
        }
    }
    return baseValue;
}

// From src/Conversation/0x007D2760_EC_Cutscene_Curve_SlopeAt.cpp
// FUNCTION: 0x007D2760
float EC::Cutscene::Curve::SlopeAt(float t)
{
    int count = (vertices.elements != 0) ? *vertices.elements : 0;
    if (count <= 1)
        return 0.0f;
    {
        if (t <= GetVertexTime(0))
        {
            t = GetVertexTime(0);
        }
        else
        {
            if (!(t >= GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1)))
            {
                goto afterStore;
            }
            t = GetVertexTime(((vertices.elements != 0) ? *vertices.elements : 0) - 1);
        }
    afterStore:
        unsigned int index = 0;
        unsigned int i = 1;
        if (GetVertexCount() > 1)
        {
            do
            {
                float v = GetVertexTime(i);
                if (v >= t)
                {
                    index = i - 1;
                    break;
                }
                i++;
            } while ((int)i < GetVertexCount());
        }
        unsigned int next = index + 1;
        double d = GetVertexTime(next);
        float seg = (float)(d - GetVertexTime(index));
        if (seg <= 1e-06f)
            return 0.0f;
        {
            int kindBuffer[4];
            unsigned char kindDefault = 0;
            unsigned char k = Gff4::ByteById(*transitions.GetStructElement(kindBuffer, index), 0x1504, kindDefault);
            switch (k)
            {
            case 0: {
                Gff4::StructReader a = Gff4::StructById(transitions.GetStructElement(index), 0x1505);
                Gff4::StructReader b = Gff4::StructById(transitions.GetStructElement(index), 0x1506);
                float points[4][2];
                points[0][0] = GetVertexTime(index);
                points[0][1] = GetVertexValue(index);
                points[1][0] = Gff4::FloatById(a, 0x14fa, 0.0f);
                points[1][1] = Gff4::FloatById(a, 0x14fb, 0.0f);
                points[2][0] = Gff4::FloatById(b, 0x14fa, 0.0f);
                points[2][1] = Gff4::FloatById(b, 0x14fb, 0.0f);
                points[3][0] = GetVertexTime(next);
                points[3][1] = GetVertexValue(next);
                return Bezier::DerivativeAt(points, t) / seg;
            }
            case 1: {
                float v1 = GetVertexValue(index);
                float v2 = GetVertexValue(next);
                return (v2 - v1) / seg;
            }
            default:
                return 0.0f;
            }
        }
    }
    return 0.0f;
}

// FUNCTION: 0x007D2AA0
bool CutscenePlayer::SetStageByTag(const ECBase::ECString &tag)
{
    if (g_clientExoApp != 0 && !stageResRef.empty() && tag.size() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        unsigned int leaderId = party->leader.Get();
        CCCreature *__restrict creature = g_clientExoApp->GetCreatureById(leaderId);
        CCArea *area = creature->Area();
        __declspec(align(16)) struct
        {
            Vector3 up;
            float upW;
            float pad0, pad1, pad2;
            float angle;
            float x, y, z, w;
        } facing;
        Vector3 &up = facing.up;
        Vector3 &dir = *(Vector3 *)&facing.x;
        __declspec(align(16)) struct
        {
            Vector3 pos;
            float posW;
            Quaternion q;
        } placement;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        if (stageAtCurrentLocation)
        {
            CCCreature *__restrict spk = g_clientExoApp->GetCreatureById(stageSpeakerId);
            if (spk == 0)
                return false;
            *(__m128 *)&placement.pos = *(__m128 *)&spk->position;
            *(__m128 *)&up = _mm_sub_ps(*(__m128 *)&creature->position, *(__m128 *)&placement.pos);
            *(__m128 *)&dir = *(__m128 *)Vector3::Normalized((Vector3 *)&placement.q, &up);
        }
        else
        {
            char *entry = (char *)area->FindNearestNamedEntry((void *)&tag, &creature->position.x);
            if (*(int *)(entry + 0x48) == 0)
                return false;

            placement.pos.CopyXYZ(entry);
            __m128 entryPosition = *(__m128 *)&placement.pos;
            _ReadWriteBarrier();
            *(__m128 *)&placement.pos = entryPosition;
            up.CopyXYZ(entry + 0xc);
            *(__m128 *)&dir = *(__m128 *)&up;
        }
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        facing.angle = Vector3::ToAngle(dir);
        facing.angle = facing.angle * 0.017453279346227646;
        Quaternion *orientation = placement.q.FromAxisAngle(&up.x, facing.angle);
        SetStage(&placement.pos, orientation);
        stageResource = Resources::Find(stageResRef, DAT_00AF046C);
        if (stageResource.resource != 0)
        {
            unsigned int sz = stageResource.Size();
            stageData = stageResource.Data();
            stageSize = sz;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x007D2CA0
bool CutscenePlayer::GetStageBounds(void *outMin, void *outMax)
{
    Stage *s = PLAYER_STAGE(this);
    if (s->data != 0 && s->size > 0x1c && *(int *)s->data == 0x20464647 && ((int *)s->data)[1] == 0x302e3456)
    {
        char ok = s->GetBounds(&stagePosition.x, &stageOrientation, static_cast<float *>(outMin),
                               static_cast<float *>(outMax));
        return reinterpret_cast<const bool &>(ok);
    }
    return false;
}

// FUNCTION: 0x007D2CF0
float *CutscenePlayer::SampleLodPosition(float *out, float time)
{
    if (lodCurves.size() != 3)
    {
        out[0] = stagePosition.x;
        out[1] = stagePosition.y;
        out[2] = stagePosition.z;
        return out;
    }
    __declspec(align(16)) Math::Vector4f pos;
    Sample(pos, lodCurves[0], lodCurves[1], lodCurves[2], time);
    __declspec(align(16)) Math::Vector4f buf;
    Vector3 *r = Quaternion::RotateVector((Vector3 *)&buf, &lodOriginOri, (Vector3 *)&pos);
    *(__m128 *)&pos = _mm_add_ps(*(__m128 *)&lodOriginPos, *(__m128 *)r);
    r = Quaternion::RotateVector((Vector3 *)&buf, &stageOrientation, (Vector3 *)&pos);
    *(__m128 *)out = _mm_add_ps(*(__m128 *)&stagePosition, *(__m128 *)r);
    return out;
}

// FUNCTION: 0x007D2E70
char __cdecl EC::Cutscene::ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                                     Math::Vector4f *outLodPosition)
{
    Resources res = Resources::Find(*(ECBase::ECString *)resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned int size = res.Size();
        void *data = res.Data();
        // Keep the original eight-byte image workspace; only the header prefix is
        // used.
        __declspec(align(4)) struct
        {
            Gff4::ImageView view;
            Gff4::ListReader list;
            Gff4::StructReader root;
            unsigned int c1[sizeof(Curve) / 4], c0[sizeof(Curve) / 4], c2[sizeof(Curve) / 4];
        } readers;
        readers.view.data = data;
        readers.view.size = size;
        if (readers.view.IsValid())
        {
            readers.view.GetRootStructReader(&readers.root);
            const wchar_t *def = L"";
            wchar_t *s;
            {
                Gff4::TemplateView tv;
                void *field = ((Gff4::TemplateView *)readers.root.GetTemplateView(&tv))->FindFieldById(0xbc2);
                s = (wchar_t *)readers.root.ReadStringPtr(field, &def);
            }
            if (s != 0)
            {
                if (wcslen(s) != 0)
                {
                    outAreaTag->Assign(s);
                    readers.root.ReadListById(&readers.list, 0x1393);
                    if (readers.list.elements == 0 || *readers.list.elements != 3)
                    {
                        Math::Vector4f z(0.0f, 0.0f, 0.0f);
                        outLodPosition->v = z.v;
                    }
                    else
                    {
                        ((Curve *)readers.c0)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(0));
                        ((Curve *)readers.c1)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(1));
                        ((Curve *)readers.c2)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(2));
                        outLodPosition->x = ((Curve *)readers.c0)->ValueAt(0.0f);
                        outLodPosition->y = ((Curve *)readers.c1)->ValueAt(0.0f);
                        outLodPosition->z = ((Curve *)readers.c2)->ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// From src/Conversation/0x007D30B0_EC_Cutscene_Actor_Action_EvalCurve.cpp
// FUNCTION: 0x007D30B0
float EC::Cutscene::Actor::Action::EvalCurve(int curveIndex, float tLocal)
{
    Curve *&c = CurveAt(curveIndex);
    float time = start + tLocal;
    return c->ValueAt(time);
}

// From src/Conversation/0x007D3100_EC_Cutscene_Actor_ActionSound_Update.cpp
// FUNCTION: 0x007D3100
void EC::Cutscene::Actor::ActionSound::Update(float dt, float tLocal)
{
    unsigned idx = 0;
    while (true)
    {
        if (idx >= curves.size())
            break;
        if (CurveAt(idx)->HasVertices() && unk28)
        {
            EclipsePrivate::ParamInfo info;
            float v = EvalCurve(idx, (volatile float &)tLocal);
            if (unk28->GetParameterInfoByIndex(idx, &info))
            {
                float val = (float)((v + 100.0) / 100.0);
                if (val > info.rangeMax)
                    val = info.rangeMax;
                if (val < info.rangeMin)
                    val = info.rangeMin;
                info.value = val;
                unk28->SetParameterByIndex(idx, &info);
            }
        }
        ++idx;
    }
    if (tLocal < 0.001 && tLocal - dt <= 0.0)
    {
        if (unk28 && !unk28->IsPlaying(1))
            unk48 = 0;
    }
    if (unk28 && !unk28->IsPlaying(1) && !unk48)
    {
        CutscenePlayer *player = actor->player;
        if (player->state == 5)
        {
            if (player->clock < stop && !player->seekMode)
            {
                float d = player->clock - start;
                unk48 = unk28->Start(0, true);
                float zero = 0.0f;
                if (d > zero)
                    unk28->SetPlaybackPositionMs((unsigned long long)(__int64)(d * 1000.0));
            }
        }
        else
        {
            unk48 = unk28->Start(0, true);
        }
    }
}

// From
// src/Conversation/0x007D32F0_EC_Cutscene_Actor_ActionMoveSpline_Update.cpp
// FUNCTION: 0x007D32F0
void EC::Cutscene::Actor::ActionMoveSpline::Update(float dt, float tLocal)
{
    struct
    {
        Math::Float4 in;
        Math::Float4 rot;
    } buffers;
    Math::Float4 &in = buffers.in;
    Math::Float4 &rot = buffers.rot;
    struct
    {
        float x, y;
    } values;
    float z;
    values.x = EvalCurve(0, tLocal);
    values.y = EvalCurve(1, tLocal);
    z = EvalCurve(2, tLocal);
    in.x = values.x;
    in.y = values.y;
    in.z = z;
    Actor *a = this->actor;
    Math::Float4 *r = (Math::Float4 *)Quaternion::RotateVector((Vector3 *)&rot, &a->originOri, (Vector3 *)&in);
    __m128 s = _mm_load_ps(&r->x);
    s = _mm_add_ps(s, *(__m128 *)&a->originPos);
    *(__m128 *)&in = s;
    this->actor->SetStagePlace((const Math::Vector4f *)&in, 1);

    Curve *const &p2 = CurveAt(2);
    Curve *const &p1 = CurveAt(1);
    Curve *const &p0 = CurveAt(0);

    float t0 = (float)(TimeValue(tLocal) + start);
    rot.x = p0->SlopeAt(t0);
    float t1 = (float)(TimeValue(tLocal) + start);
    rot.y = p1->SlopeAt(t1);
    float t2 = (float)(TimeValue(tLocal) + start);
    rot.z = p2->SlopeAt(t2);
    *(__m128 *)&this->actor->travelSlope = *(__m128 *)&rot;
}

// From src/Conversation/0x007D3460_EC_Cutscene_Actor_ActionRotate_Update.cpp
// FUNCTION: 0x007D3460
void EC::Cutscene::Actor::ActionRotate::Update(float dt, float tLocal)
{
    float yaw = EvalCurve(0, tLocal);
    float pitch = EvalCurve(1, tLocal);
    float roll = EvalCurve(2, tLocal);
    Quaternion r;
    actor->SetStageLocalOrientation(
        *Quaternion::Multiply(&r, actor->originOri, Quaternion::FromYawPitchRoll(yaw, pitch, roll)), 1);
}

// From src/Conversation/0x007D3500_EC_Cutscene_Actor_ActionCameraFOV_Update.cpp
// FUNCTION: 0x007D3500
void EC::Cutscene::Actor::ActionCameraFOV::Update(float dt, float tLocal)
{
    this->actor->fov = this->EvalCurve(0, tLocal);
}

// From
// src/Conversation/0x007D3520_EC_Cutscene_Actor_ActionLightRadius_Update.cpp
// FUNCTION: 0x007D3520
void EC::Cutscene::Actor::ActionLightRadius::Update(float dt, float tLocal)
{
    this->actor->SetLightRadius(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007D3550_EC_Cutscene_Actor_ActionLightIntensity_Update.cpp
// FUNCTION: 0x007D3550
void EC::Cutscene::Actor::ActionLightIntensity::Update(float dt, float tLocal)
{
    this->actor->SetLightIntensity(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007D3580_EC_Cutscene_Actor_ActionLightColor_Update.cpp
// FUNCTION: 0x007D3580
void EC::Cutscene::Actor::ActionLightColor::Update(float dt, float tLocal)
{
    float c0 = EvalCurve(0, tLocal);
    float c1 = EvalCurve(1, tLocal);
    float color[4];
    color[0] = c0;
    color[1] = c1;
    color[2] = EvalCurve(2, tLocal);
    color[3] = 1.0f;
    actor->SetLightColor(color);
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D35F0
void Actor::ActionLinkToActor::Reset()
{
    Unlink();
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D3600
void *EC::Cutscene::Actor::GetStagePlacePosition(void *out, void *placeTag)
{
    float *position = (float *)out;
    __declspec(align(16)) float orientation[3];
    CutscenePlayer *p = player;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    PLAYER_STAGE(p)->GetPlacePose(placeTag, position, orientation);
    return out;
}

// From src/Conversation/0x007D3830_EC_Cutscene_VectorContains.cpp
// FUNCTION: 0x007D3830 ECBase::ECDynArray<float>::VectorContains
template bool ECBase::ECDynArray<float>::VectorContains(const float &);

// FUNCTION: 0x007D38B0 ECBase::ECDynArray<float>::Back

// From src/Conversation/0x007D3910_EC_Cutscene_VectorIndexOf.cpp
// FUNCTION: 0x007D3910
template <>
int __fastcall EC::Cutscene::VectorIndexOf<EC::Cutscene::Actor::ClipRecord>(
    std::vector<EC::Cutscene::Actor::ClipRecord> *records, void *, const EC::Cutscene::Actor::ClipRecord &record)
{
    std::vector<Actor::ClipRecord>::iterator it = std::find(records->begin(), records->end(), record);
    if (it == records->end())
        return -1;
    return static_cast<int>(it - records->begin());
}

// FUNCTION: 0x007D3A10
void CutscenePlayer::UpdateLodPositions(float t)
{
    if (area != 0)
    {
        EC::ChunkManager *cm = area->chunkManager_658;
        if (cm != 0)
        {
            Math::Vector4f p;
            SampleLodPosition((float *)&p, t);
            *(__m128 *)&cm->streamPoint = *(__m128 *)&p;
            double time = t + 1.0;
            if (!(runTime > time))
            {
                time = runTime;
            }
            SampleLodPosition((float *)&p, (float)time);
            *(__m128 *)&cm->lodPosition = *(__m128 *)&p;
        }
    }
}

// FUNCTION: 0x007D3A90
void *EC::Cutscene::Actor::GetExtendedGadOrientation(void *outQuat)
{
    Quaternion *out = (Quaternion *)outQuat;
    *out = *(Quaternion *)Math::VectorUA4f::UnitW();
    for (BlendGadRecord *it = extendedList.Begin(); it != extendedList.End(); ++it)
    {
        if (it->flag && it->weight < 0.0f)
        {
            Quaternion product;
            *out = *Quaternion::Multiply(&product, it->orientation, *out);
        }
    }
    return out;
}

// FUNCTION: 0x007D3BC0
void EC::Cutscene::Actor::ResetClipGads()
{
    for (ClipRecord *it = clipRecords.Begin(); it != clipRecords.End(); ++it)
    {
        ((ActionPlayAnimation *)it->i40)->ResetAppliedGad();
    }
}

// FUNCTION: 0x007D3C80
void EC::Cutscene::Actor::ActionPlayAnimation::RotateGadDelta(void *vec)
{
    Actor *a = actor;
    if (a->player->henchmanActor == a)
    {
        __declspec(align(16)) float y[4];
        Vector3 *r = Quaternion::RotateVector(
            (Vector3 *)y, &static_cast<const Quaternion &>(a->GetStageLocalOrientation()), (const Vector3 *)vec);
        *(__m128 *)vec = *(__m128 *)r;
    }
    {
        __declspec(align(16)) float x[4];
        __declspec(align(16)) float y[4];
        Vector3 *r2 = Quaternion::RotateVector((Vector3 *)x, (const Quaternion *)actor->GetExtendedGadOrientation(y),
                                               (const Vector3 *)vec);
        *(__m128 *)vec = *(__m128 *)r2;
    }
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D3CF0
void Actor::ActionLinkToActor::Update(float dt, float tLocal)
{
    struct
    {
        Graphics::IBaseObject *self;
        Actor *target;
    } models;
    Actor *target = (Actor *)actor->player->FindActorById(actorId);
    if (target == 0)
        return;
    if (name.empty() && field4C != -1)
    {
        if (flag49)
        {
            Graphics::IBaseObject *m = target->GetModelHandle();
            if (m != 0)
            {
                GraphicsStructures::CrustHookMap *map = m->GetCrustMap();
                if (map != 0)
                {
                    void **slot = map->FindSlot(field4C);
                    if (*slot != 0)
                    {
                        const HookList *hooks = static_cast<const HookList *>(*slot);
                        GraphicsStructures::ObjectNode *h =
                            static_cast<GraphicsStructures::ObjectNode *>(*hooks->begin());
                        name.operator=(*(ECBase::ECString *)h->GetName());
                    }
                }
            }
        }
        else
        {
            C2DASource *t = g_rules->gdaStore->FindTable(0x5b);
            if (t != 0)
                t->GetStringByRowId(field4C, 0x90028895, &name);
        }
    }
    models.self = actor->GetModelHandle();
    Graphics::IAnimatable *b = 0;
    GraphicsStructures::ObjectNode *c = 0;
    Graphics::IBaseObject *th = target->GetModelHandle();
    target = (Actor *)th;
    if (th != 0 && th->AsAnimatable() != 0)
    {
        b = th->AsAnimatable();
        if (name.empty())
            c = (GraphicsStructures::ObjectNode *)b->slot26();
        else
            c = b->FindNodeByName(&name);
    }
    if (models.self != 0 && c != 0)
    {
        if (flag48)
        {
            struct
            {
                Quaternion rot;
                Quaternion ori;
            } rotations;
            Quaternion conj;
            Math::Vector4f pos;
            {
                Actor *a = actor;
                __declspec(align(16)) Math::Vector4f d;
                __declspec(align(16)) Math::Vector4f stagePos;
                __m128 p0 = _mm_load_ps(a->GetStageLocalPosition(&stagePos.x));
                __m128 p1 = _mm_load_ps(&a->originPos.x);
                _mm_store_ps(&d.x, _mm_sub_ps(p0, p1));
                float *r = (float *)Quaternion::RotateVector((Vector3 *)&rotations.rot,
                                                             actor->originOri.Conjugate(&conj), (Vector3 *)&d);
                pos.x = r[0];
                pos.y = r[1];
                pos.z = r[2];
                pos.w = 1.0f;
            }
            Quaternion::Multiply(&rotations.ori, *actor->originOri.Conjugate(&conj),
                                 *new (&rotations.rot) Quaternion(actor->GetStageLocalOrientation()));
            models.self->AttachToObjectNode((GraphicsStructures::Object *)b, c, (const ECBase::ECString *)c->GetName(),
                                            (const Math::VectorUA4f *)&pos, (const Math::VectorUA4f *)&rotations.ori);
            if (actor->player->state == 5)
            {
                b->UpdateAnimationNow();
                Math::Vector4f p;
                p.x = 0;
                p.y = 0;
                p.z = 0;
                p.w = 1.0f;
                Quaternion q;
                q.x = 0;
                q.y = 0;
                q.z = 0;
                q.w = 1.0f;
                c->UpdateAndGetWorldTranslation(&p.x);
                c->UpdateAndGetWorldRotation(&q.x);
                {
                    Quaternion tmp3;
                    actor->SetModelPlace((Math::Vector4f *)((Vector3 *)&tmp3)
                                             ->FromHomogeneous(Math::Vector4f::AddHomogeneous(
                                                 (Math::Vector4f *)&conj, &p,
                                                 (Math::Vector4f *)Quaternion::RotateVector4(
                                                     (Math::Float4 *)&rotations.rot, &q, (Math::Float4 *)&pos))),
                                         1);
                }
                {
                    Quaternion product;
                    actor->SetOrientation(*Quaternion::Multiply(&product, q, rotations.ori), true);
                }
                actor->hasClipTravelTransform = 1;
                actor->clipTravelPosition.NormalizedW(&p.x);
                Actor *a = actor;
                a->clipTravelOrientation = q;
            }
        }
        else
        {
            models.self->AttachToObjectNode((GraphicsStructures::Object *)b, c, (const ECBase::ECString *)c->GetName(),
                                            0, 0);
        }
        if (tLocal >= stop - start)
            models.self->DetachFromNode(c);
    }
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D4220
void EC::Cutscene::Actor::SetVisible(bool visible)
{
    Graphics::IBaseObject *m = GetModelHandle();
    if (m == 0)
        return;
    {
        unsigned i = 0;
        for (; i < player->actors.size(); ++i)
        {
            if (player->actors[i] == 0)
                continue;
            Actor *other = player->actors[i];
            int target = other->crustTarget;
            if (target != -1 && target == actorId)
            {
                unsigned char on = m->GetFlags() & 1;
                bool isOn = (on == 1);
                if (isOn == visible)
                    return;
                if (visible)
                    m->SetFlagBits(1);
                else
                    m->ClearFlagBits(1);
                m->SetTransformsDirty(true);
                return;
            }
        }
        Graphics::ISceneInstance *scene = player->scene;
        if (scene != 0)
        {
            m = GetModelHandle();
            if (m != 0)
            {
                int local = (int)m - 8;
                bool contained = scene->GetObjects()->Contains(&local);
                if (contained == true && visible == true)
                    return;
                _ReadWriteBarrier();
                if (contained == false && visible == false)
                    return;
                {
                    CCCreature *c = GetMappedCreature();
                    AnimBase *e;
                    if (c != 0)
                        e = c->GetAnimation();
                    else
                        e = GetEntity();
                    if (e != 0)
                    {
                        if (visible == true)
                        {
                            e->AddToScene(scene);
                            if (c != 0)
                            {
                                c->SetEffectsActive(true);
                                return;
                            }
                        }
                        else
                        {
                            e->RemoveFromScene();
                            if (c != 0)
                            {
                                c->SetEffectsActive(false);
                                return;
                            }
                        }
                    }
                    else
                    {
                        if (visible == true)
                        {
                            scene->AddObject(m, 1);
                            return;
                        }
                        scene->RemoveObject(m, false);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007D4410
void EC::Cutscene::Actor::DetachCrust(int hostActorId, int crustActorId)
{
    Actor *host = player->FindActorById(hostActorId);
    Actor *crust = player->FindActorById(crustActorId);
    if (host != 0 && crust != 0)
    {
        Graphics::IBaseObject *a = host->GetModelHandle();
        Graphics::IBaseObject *b = crust->GetModelHandle();
        if (a != 0 && b != 0)
        {
            a->DetachEffectObject(b);
            a->UnbindEmittersFromPhysics(b);
            b->ClearFlagBits(1);
            crust->crustApplied = 0;
            crust->crustTarget = -1;
            static_cast<ECBase::ECDynArray<unsigned int> *>(&host->crustActorIds)
                ->RemoveValue((unsigned int)crustActorId);
        }
    }
}

// From
// src/Conversation/0x007D44C0_EC_Cutscene_Actor_ActionChangeVisibility_Update.cpp
// FUNCTION: 0x007D44C0
void EC::Cutscene::Actor::ActionChangeVisibility::Update(float dt, float tLocal)
{
    this->actor->SetVisible(this->visible);
}

namespace EC
{
namespace Cutscene
{
// FUNCTION: 0x007D44D0
void Actor::ActionChangeVisibility::Reset()
{
    CCCreature *creature = this->actor->GetMappedCreature();
    if (creature != 0)
    {
        SEffectsHolder *holder = static_cast<SEffectsHolder *>(creature);
        this->actor->SetVisible(holder->IsActive());
        return;
    }
    this->actor->SetVisible(true);
}

} // namespace Cutscene

} // namespace EC

// From
// src/Conversation/0x007D4500_EC_Cutscene_Actor_ActionFrameBufferEffect_Update.cpp
// FUNCTION: 0x007D4500
void EC::Cutscene::Actor::ActionFrameBufferEffect::Update(float dt, float tLocal)
{
    if (effect == 0)
        return;
    if (addedToScreenList == 0)
    {
        g_screenFrameBufferEffects.Add(effect, 1);
        addedToScreenList = 1;
    }
    Actor *ac = actor;
    effect->SetEnabled(ac->master != 0 || ac->player->cameraActor == actor);

    unsigned i = 0;
    int off = 0;
    for (; i < keys.InlineSize(); i++, off += 12)
    {
        Key *valueKey = DefaultAt(keys, i, off);
        float value = valueKey->def;
        if (KeyAtUncached(keys, i, off)->curve != -1)
        {
            value = EvalCurve(KeyAt(keys, i, off)->curve, tLocal);
        }
        KeyAt(keys, i, off)->res->SetValue(value);
    }

    unsigned j = 0;
    int off2 = 0;
    for (; j < parameters.InlineSize(); j++, off2 += 24)
    {
        ParameterValue p = *ParamAt(parameters, j, off2);
        for (int k = 0; k < 4; k++)
        {
            int c = p.curve[k];
            if (c != -1)
                p.v[c] = EvalCurve(c, tLocal);
        }
        Math::VectorUA4f tmp(p.v);
        reinterpret_cast<Math::VectorUA4f *>(ParamAtTarget(parameters, j, off2)->target->vecRaw)
            ->Math::VectorUA4f::VectorUA4f((const void *)&tmp);
    }

    if (timeResource != 0)
    {
        switch (timeResource->kind)
        {
        case 3:
            ((Renderer::FBFloat32Resource *)timeResource)->SetValue(tLocal);
            break;
        case 5:
            ((Renderer::FBFloat32Resource *)timeResource)->rangeMin = tLocal;
            break;
        }
    }
    float duration = stop - start;
    if (tLocal >= duration)
    {
        Renderer::FrameBufferEffect *e = effect;
        g_screenFrameBufferEffects.effects.RemoveValue(e);
        addedToScreenList = 0;
    }
}

// From
// src/Conversation/0x007D4800_EC_Cutscene_Actor_ActionFrameBufferEffect_Reset.cpp
// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    Renderer::FrameBufferEffect *entry = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(entry);
    addedToScreenList = 0;
}

// FUNCTION: 0x007D55F0 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::RemoveAt

// FUNCTION: 0x007D6080
void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)
{
    unsigned int i = 0;
    while (i < clipRecords.InlineSize())
    {
        ClipRecord *r = ClipAt(clipRecords, i);
        double start = r->f38;
        double t = time;
        if (!(t < start || t >= r->f3c))
        {
            ++i;
        }
        else
        {
            RemoveAnimation(&r->name, &r->desc);
            reinterpret_cast<ActionPlayAnimation *>(r->i40)->UndoAppliedGad();
            clipRecords.RemoveAt(i);
        }
    }
}

// FUNCTION: 0x007D6140
void EC::Cutscene::Actor::UpdatePose(float t)
{
    float clipTime;
    if (!usesPose)
        return;
    if (transitionLength == 0.0f && transitionClip.size() && treeName.size())
    {
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            Animation::AnimationManager::Get()->GetTree(player->blendtree);
        if (tree.target)
        {
            int index = tree.Get()->FindEntryIndex(transitionClip.c_str());
            if (index != -1)
            {
                transitionLength = GetClipLength(static_cast<const wchar_t *>(tree.Get()->GetNodeClipName(index)));
            }
        }
        if (transitionLength == 0.0f)
            transitionClip.Assign(L"");
    }
    RemoveAnimationsNotCovering(t);
    if (previousPoseClip.size() && t < transitionDelay)
    {
        clipTime = t + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, clipTime, weight);
    }
    else if (t < transitionDelay + transitionLength && transitionClip.size())
    {
        float blend;
        clipTime = t - transitionDelay;
        blend = 1.0f;
        if (clipTime <= 0.5f)
        {
            blend = clipTime * 2.0f;
            float weight = ((1.0f - animationWeightSum) * (1.0f - blend) < 0.0f)
                               ? 0.0f
                               : (1.0f - animationWeightSum) * (1.0f - blend);
            PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, t + poseTimeIn, weight);
        }
        else
        {
            RemoveAnimation(&treeName, &previousPoseClip);
            previousPosePlaying = false;
        }
        float weight = ((1.0f - animationWeightSum) * blend < 0.0f) ? 0.0f : (1.0f - animationWeightSum) * blend;
        PlayOrUpdateAnimation(&transitionPlaying, &treeName, &transitionClip, clipTime, weight);
        realignWanted = true;
    }
    else
    {
        RemoveAnimation(&treeName, &previousPoseClip);
        RemoveAnimation(&treeName, &transitionClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        if (previousPoseClip.size())
            poseTimeIn = 0.0f;
        realignWanted = !posePlaying;
        realignForced = !posePlaying;
        if (!posePlaying && !transitionClip.size() && previousPose != pose && GetLookAt())
        {
            GetLookAt()->ResetToNeutral();
            GetLookAt()->ClearEyeOffsetRotation();
            realignSkipsToleranceTest = true;
        }
        clipTime = (t - transitionLength - transitionDelay) * poseSpeed + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&posePlaying, &treeName, &poseClip, clipTime, weight);
        AnimBase *entity;
        if (followerEntryFound && (entity = GetEntity()) != 0)
        {
            float w = (1 < animationWeightSum ? 1 : animationWeightSum) < DAT_00ADE210
                          ? 0.0f
                          : (1 < animationWeightSum ? 1 : animationWeightSum);
            entity->SetRootWeightById(1, 1.0f - w, -1.0f);
            entity->SetWeight(&player->blendtreeName, w, -1.0f, &player->blendtreeName);
        }
        Conversation::Participant *participant =
            static_cast<Conversation::Participant *>(FindConversationParticipant());
        if (participant)
            participant->poseTime = clipTime;
    }
    ResetModel();
}

// From src/Conversation/0x007D7080_CutscenePlayer_BindRecord_BindRecord.cpp
// FUNCTION: 0x007D7080
CutscenePlayer::BindRecord::BindRecord(const BindRecord *src)
    : objectId(src->objectId), position(src->position), facing(src->facing), finalPos(src->finalPos),
      finalOri(src->finalOri), putBack(src->putBack), animationTreeNames(src->animationTreeNames)
{
}

// From src/Conversation/0x007D7100_CutscenePlayer_BindRecord_operator.cpp
// FUNCTION: 0x007D7100
CutscenePlayer::BindRecord &CutscenePlayer::BindRecord::operator=(const BindRecord &src)
{
    objectId = src.objectId;
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    facing.x = src.facing.x;
    facing.y = src.facing.y;
    facing.z = src.facing.z;
    finalPos.x = src.finalPos.x;
    finalPos.y = src.finalPos.y;
    finalPos.z = src.finalPos.z;
    finalOri.x = src.finalOri.x;
    finalOri.y = src.finalOri.y;
    finalOri.z = src.finalOri.z;
    finalOri.w = src.finalOri.w;
    putBack = src.putBack;
    animationTreeNames = src.animationTreeNames;
    return *this;
}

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

static __forceinline void ScaleConversationTurn(float factor, const Math::Vector4f &turn, Math::Vector4f &offset)
{
    offset.x = factor * turn.x;
    offset.y = factor * turn.y;
    offset.z = factor * turn.z;
}

// FUNCTION: 0x007D79C0 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear

// FUNCTION: 0x007D7AC0 ECBase::ECDynArray<Resources>::SwapRemoveAt

// From src/Core/0x007D7B80_Elem16_Elem16.cpp
// FUNCTION: 0x007D7B80
Elem16::Elem16(const Elem16 &src) : list0(src.list0)
{
    d = src.d;
}

// FUNCTION: 0x007D7CE0
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry() : list0(0), list1(0)
{
}

// FUNCTION: 0x007D7D50
char CutscenePlayer::AreResourcesLoaded()
{
    unsigned int index = 0;
    while (index < preloads.size())
    {
        if (preloads.GetOrDefault(index)->State() != 2)
        {
            if ((flags & 1) == 0)
            {
                return 0;
            }
            if (!Resources::WaitLoaded(preloads.GetOrDefault(index)))
            {
                preloads.SwapRemoveAt(index);
                state = 6;
                return 0;
            }
        }
        index = index + 1;
    }
    return 1;
}

// The tag's character at i, or its terminator when the tag is shorter (the same clamp as
// ECString::_Ptr_at_clamped 0x00403E00).
static __forceinline const wchar_t &TagCharAt(const ECBase::ECString &tag, unsigned int i)
{
    return i <= tag.size() ? tag[i] : tag[tag.size()];
}

// FUNCTION: 0x007D7E00
void CutscenePlayer::MoveHenchmanActorsToEnd()
{
    unsigned int count = actors.size();
    unsigned int moved = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->mappingTag.StartsWith(L"HENCHMAN ", 9))
        {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
            ++moved;
        }
    }
    // Order the moved henchmen by the character after "HENCHMAN ".
    unsigned int total = actors.size();
    for (unsigned int i = total - moved; i < total; ++i)
    {
        if (actors[i] != 0)
        {
            for (unsigned int j = i + 1; j < total; ++j)
            {
                if (actors[j] != 0 && TagCharAt(actors[j]->mappingTag, 9) < TagCharAt(actors[i]->mappingTag, 9))
                {
                    EC::Cutscene::Actor *swap = actors[i];
                    actors[i] = actors[j];
                    actors[j] = swap;
                }
            }
        }
    }
}

// FUNCTION: 0x007D80A0
void CutscenePlayer::MoveCrustActorsToEnd()
{
    unsigned int count = actors.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->crustTarget != -1)
        {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
        }
    }
}

// FUNCTION: 0x007D8140
bool CutscenePlayer::LoadSoundProject(const ECBase::ECString &project)
{
    if (SoundManager::Get()->LoadProject((void *)&project, false))
    {
        soundProjects.push_back(project);
        return true;
    }
    return false;
}

// FUNCTION: 0x007D8180
void EC::Cutscene::Actor::AddBlendGad(float weight, float *position, float *orientation)
{
    BlendGadRecord rec;
    rec.weight = weight;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = 0;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    blendList.push_back(rec);
}

// FUNCTION: 0x007D81E0
void EC::Cutscene::Actor::AddExtendedGad(float time, float *position, float *orientation, unsigned char flag)
{
    BlendGadRecord rec;
    rec.weight = time;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = flag;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    extendedList.push_back(rec);
}

// FUNCTION: 0x007D8240
void EC::Cutscene::Actor::ApplyBlendGads()
{
    float sum = 0.0f;
    BlendGadRecord *it = blendList.Begin();
    while (it != blendList.End())
    {
        sum = it->weight + sum;
        ++it;
    }
    if (1e-06 < sum)
    {
        it = blendList.Begin();
        while (it != blendList.End())
        {
            float t = it->weight / sum;
            __declspec(align(16)) Vector3 v(it->position[0], it->position[1], it->position[2]);
            Math::Vector4f offset;
            offset.x = v.x * t;
            offset.y = v.y * t;
            offset.z = v.z * t;
            Quaternion q;
            Quaternion::Slerp(&q, (const Quaternion *)Math::VectorUA4f::UnitW(), &it->orientation, t);
            Math::Vector4f place;
            Math::Vector4f curPos;
            const __m128 cur = *reinterpret_cast<const __m128 *>(GetStageLocalPosition(&curPos.x));
            place.v = _mm_add_ps(offset.v, cur);
            SetStagePlace(&place, 0);
            Quaternion prod;
            SetStageLocalOrientation(*Quaternion::Multiply(&prod, q, GetStageLocalOrientation()), false);
            ++it;
        }
    }
    blendList.Clear(false);
}

// FUNCTION: 0x007D84A0
void EC::Cutscene::Actor::ApplyExtendedGads()
{
    BlendGadRecord *cur = extendedList.Begin();
    for (; cur != extendedList.End(); ++cur)
    {
        if (cur->weight < 0.0f)
        {
            Math::Vector4f offset;
            offset.x = cur->position[0];
            offset.y = cur->position[1];
            offset.z = cur->position[2];
            Math::Vector4f pos;
            Math::Vector4f sum;
            float *p = GetStageLocalPosition((float *)&pos);
            _mm_store_ps((float *)&sum, _mm_add_ps(_mm_load_ps(p), _mm_load_ps((float *)&offset)));
            SetStagePlace(&sum, 0);
            Quaternion product;
            SetStageLocalOrientation(*Quaternion::Multiply(&product, cur->orientation, GetStageLocalOrientation()),
                                     false);
        }
        else
        {
            Math::Vector4f pos;
            pos.x = cur->position[0];
            pos.y = cur->position[1];
            pos.z = cur->position[2];
            AddBlendGad(cur->weight, (float *)&pos, (float *)&cur->orientation);
        }
    }
}

// FUNCTION: 0x007D8610
void EC::Cutscene::Actor::UpdateBetweenCategories(int fromCategory, int toCategory, float time)
{
    if (fromCategory <= 20 && toCategory > 20)
    {
        UpdatePose(time);
        ApplyExtendedGads();
        ApplyBlendGads();
        ResetClipGads();
        if (GetLookAt())
        {
            if (pose == -1 && previousPose != -1 && time < 0.0001)
            {
                GetLookAt()->ResetToNeutral();
                GetLookAt()->ClearEyeOffsetRotation();
                realignWanted = true;
                realignSkipsToleranceTest = true;
                realignForced = true;
            }
            if (HasHeadtrackingAction())
            {
                if (time < 0.0001 && GetLookAt())
                {
                    realignWanted = true;
                    realignForced = true;
                    if (player->state == 5)
                        realignSkipsToleranceTest = true;
                }
                if (HasRealignContAt(time))
                    realignWanted = true;
                RealignOrientation(time);
            }
        }
    }

    if (fromCategory < 50 && toCategory >= 50)
    {
        if (cameraTarget != -1)
        {
            if (!cameraTargetActor)
                cameraTargetActor = player->FindActorById(cameraTarget);
            if (cameraTargetActor)
            {
                AlignedVec3 direction;
                AlignedVec3 normalized;
                {
                    Math::Vector4f target, position;
                    cameraTargetActor->GetStageLocalPosition(&target.x);
                    GetStageLocalPosition(&position.x);
                    _mm_store_ps(&direction.v.x, _mm_sub_ps(target.v, position.v));
                }

                _mm_store_ps(&direction.v.x, _mm_load_ps(&Vector3::Normalized(&normalized.v, &direction.v)->x));
                float yaw = Vector3::ToAngle(direction.v);
                float pitch = Vector3::Elevation(&direction.v);
                float roll = Quaternion::Roll(GetStageLocalOrientation());
                Quaternion result = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
                SetStageLocalOrientation(result, false);
            }
        }

        if (player->cameraActor == this && player->conversation)
        {
            Math::Vector4f offset(0.0f, 0.0f, 0.0f);
            _mm_store_ps(&player->conversation->cameraTurnOffset.x, offset.v);
            if (time <= 3.0f)
            {
                ScaleConversationTurn(static_cast<float>(1.0 - time / 3.0), player->conversationTurnOffset, offset);
                Quaternion result;
                SetStageLocalOrientation(
                    *Quaternion::Multiply(&result, GetStageLocalOrientation(),
                                          Quaternion::FromYawPitchRoll(offset.x, offset.y, offset.z)),
                    false);
                *reinterpret_cast<__m128 *>(&player->conversation->cameraTurnOffset) =
                    _mm_add_ps(*reinterpret_cast<__m128 *>(&player->conversation->cameraTurnOffset), offset.v);
            }
        }
    }
}

// From src/Conversation/0x007D8920_EC_Cutscene_Actor_Reset.cpp
// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    nextRealignTime = 0.0f;
    for (unsigned i = 0; i < clipRecords.size(); ++i)
    {
        RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);
    }
    clipRecords.Clear(false);
    if (usesPose)
    {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList.Clear(false);
    extendedList.Clear(false);
    for (unsigned k = 0; k < actions.size(); ++k)
    {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt *lk = GetLookAt();
    void *p = FindConversationParticipant();
    if (p == 0 && lk != 0)
    {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}

// From src/Conversation/0x007D8B00_EC_Cutscene_Actor_CollectStepTimes.cpp
// FUNCTION: 0x007D8B00
void EC::Cutscene::Actor::CollectStepTimes(float prev, float time, std::vector<float> &outTimes)
{
    ECBase::ECDynArray<float> &times = static_cast<ECBase::ECDynArray<float> &>(outTimes);
    for (unsigned i = 0; i < actions.size(); ++i)
    {
        if (actions[i]->start >= prev && actions[i]->start <= time &&
            (_ReadWriteBarrier(), !times.VectorContains(actions[i]->start)))
            outTimes.push_back(actions[i]->start);

        if (actions[i]->stop >= prev && (_ReadWriteBarrier(), actions[i]->stop <= time) &&
            !times.VectorContains(actions[i]->stop))
            outTimes.push_back(actions[i]->stop);

        if (usesPose && transitionLength > 0.0f)
        {
            float t = transitionDelay + transitionLength;
            if (t >= prev && t <= time && !times.VectorContains(t))
                outTimes.push_back(t);
        }

        if (player->state == 5 && actions[i]->WantsSubsteps())
        {
            float t = (int)(prev * 30.0 + 0.5) / 30.0f;
            while (t < prev)
                t += g_secondsPerAnimationFrame;
            while (t < time)
            {
                if (!times.VectorContains(t))
                    outTimes.push_back(t);
                t += g_secondsPerAnimationFrame;
            }
        }
    }
}

// FUNCTION: 0x007D8EB0
bool EC::Cutscene::Actor::TraceGroundHeight(float *position, float range)
{
    static const float s_noGroundHeight = -100000.0f;
    Physics::IPhysicsScene *scene = (Physics::IPhysicsScene *)player->scene->GetPhysicsScene(0);
    if (scene == 0)
        return false;

    bool found = false;
    float height = s_noGroundHeight;
    Math::Vector4f from;
    from.x = position[0];
    from.y = position[1];
    from.z = range + position[2];

    ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
    RaycastDown(scene, &hits, &from, Math::Vector4f(0.0f, 0.0f, -1.0f), 0x24, 0);

    for (unsigned int i = 0; i < hits.size(); ++i)
    {
        Math::CollisionOutputParameter *e = ElemAt(hits, i);
        if (!(GetFlagByte(e) & 1))
        {
            found = true;
            e = ElemAt(hits, i);
            float h = e->pointZ;
            height = MaxHeight(height, h);
        }
    }
    if (found)
        position[2] = height;
    return found;
}

// From src/Conversation/0x007D9040_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007D9040
EC::Cutscene::Actor::Action::~Action()
{
    curves.DeleteAll(false);
}

// From src/Conversation/0x007D90A0_EC_Cutscene_Actor_Action_LoadCurves.cpp
// FUNCTION: 0x007D90A0
void EC::Cutscene::Actor::Action::LoadCurves(void *gffStruct)
{
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    Gff4::ListReader list;
    struct
    {
        int a, b, c, d;
    } view;
    reader->ReadList(&list, ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x14b7));
    curves.resize(list.first ? *list.first : 0);
    for (unsigned int i = 0; i < (list.first ? *list.first : 0); ++i)
    {
        CurveAt(i) = new Curve(&list.GetStructElement(i));
    }
}

// From
// src/Conversation/0x007D91A0_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007D91A0
EC::Cutscene::Actor::ActionSound::~ActionSound()
{
    if (unk28 != 0)
    {
        SoundEventInstance *local = unk28;
        Emitter *em = &actor->soundEmitter;
        em->instances.RemoveValue(local);
        if (actor->player->skipped == 0)
        {
            unk28->PinProject(true);
        }
        else
        {
            if (unk28 == 0)
                goto done;
            delete unk28;
        }
        unk28 = 0;
    }
done:;
}

// From
// src/Conversation/0x007D9270_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    noiseTables.DeleteAll(false);
}

// FUNCTION: 0x007D92E0
void EC::Cutscene::Actor::ActionPlayAnimation::ApplyGadStep(float tLocal, float weight)
{
    Quad vec;
    unsigned int v = (gadPositionData == 0 || gadPositionListOffset == -1)
                         ? 0
                         : *(unsigned int *)(gadPositionListOffset + gadPositionData);
    _ReadWriteBarrier();
    AnimClip::SampleVectorKeys((float *)&vec, (void *)(gadPositionData + gadPositionListOffset + 4), v >> 2, tLocal);

    unsigned int w = (gadRotationData == 0 || gadRotationListOffset == -1)
                         ? 0
                         : *(unsigned int *)(gadRotationListOffset + gadRotationData);
    Quad rot;
    AnimClip::SampleRotationKeys((float *)&rot,
                                 *(unsigned char *volatile *)&gadRotationData +
                                     *(volatile unsigned int *)&gadRotationListOffset + 4,
                                 w / 5, tLocal);

    RotateGadDelta(&vec);
    if (blendsGad == 0)
    {
        Quaternion tmp;
        float *p = actor->GetStageLocalPosition(&tmp.x);
        Quad pos;
        *(__m128 *)&pos = _mm_add_ps(*(__m128 *)p, *(__m128 *)&vec);
        actor->SetStagePlace((const Math::Vector4f *)&pos, 0);
        actor->SetStageLocalOrientation(*Quaternion::Multiply((Quaternion *)&pos,
                                                              *new (&tmp) Quaternion(actor->GetStageLocalOrientation()),
                                                              *(Quaternion *)&rot),
                                        false);
        _mm_store_ps((float *)&gad, _mm_load_ps((float *)&vec));
        appliedGadRotation.x = rot.x;
        appliedGadRotation.y = rot.y;
        appliedGadRotation.z = rot.z;
        appliedGadRotation.w = rot.w;
        return;
    }
    actor->AddBlendGad(weight, (float *)&vec, (float *)&rot);
}

// FUNCTION: 0x007D9450
void EC::Cutscene::Actor::ActionPlayAnimation::AddExtendedGadAtEnd(float time)
{
    int positionCount;
    if (gadPositionData != 0 && (int)gadPositionListOffset != -1)
    {
        positionCount = *(int *)(gadPositionData + gadPositionListOffset);
    }
    else
    {
        positionCount = 0;
    }
    int positionStart = positionCount - 3;
    float z = Gff4::ReadFloat((void *volatile &)gadPositionData, gadPositionListOffset + 4 + (positionStart + 2) * 4);
    float y = Gff4::ReadFloat((void *)gadPositionData, gadPositionListOffset + 4 + (positionStart + 1) * 4);
    AxisVector3 position;
    position.x = Gff4::ReadFloat((void *)gadPositionData, gadPositionListOffset + 4 + positionStart * 4);
    position.y = y;
    position.z = z;

    int rotationCount;
    if (gadRotationData != 0 && (int)gadRotationListOffset != -1)
    {
        rotationCount = *(int *)(gadRotationData + gadRotationListOffset);
    }
    else
    {
        rotationCount = 0;
    }
    int rotationStart = rotationCount - 4;
    Quaternion rotation;
    rotation.x = Gff4::ReadFloat((void *volatile &)gadRotationData, gadRotationListOffset + 4 + rotationStart * 4);
    rotation.y = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 1) * 4);
    rotation.z = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 2) * 4);
    rotation.w = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 3) * 4);

    RotateGadDelta(&position);
    float endTime = blendsGad ? time : -1.0f;
    actor->AddExtendedGad(endTime, &position.x, &rotation.x, includeInExtendedGadOrientation);
}

// FUNCTION: 0x007D95C0
EC::Cutscene::Actor::ActionPlayAnimation::~ActionPlayAnimation()
{
    Actor *a = actor;
    a->RemoveAnimation(&a->player->blendtreeName, &name28);
}

namespace EC
{
namespace Cutscene
{
#pragma inline_depth()

// FUNCTION: 0x007D9660
Actor::ActionLinkToActor::~ActionLinkToActor()
{
    Unlink();
}

} // namespace Cutscene

} // namespace EC

// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    Renderer::FrameBufferEffect *e = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(e);
    if (effect)
    {
        delete effect;
    }
}

static __forceinline const wchar_t *ReadName(Gff4::StructReader &reader, unsigned id)
{
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &fallback));
}

static __forceinline Gff4::ListReader ReadParameters(Gff4::StructReader &reader)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(0x1592);
    if (field)
    {
        int fieldOffset = field->offset;
        unsigned offset;
        memcpy(&offset, fieldOffset + reader.dataPtr, sizeof(offset));
        if (offset != ~0u)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            unsigned image = reinterpret_cast<unsigned>(reader.image);
            unsigned base = reader.image->dataBase + image;
            return Gff4::ListReader(base + offset, image, reader.imageSize, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

// From
// src/Conversation/0x007D9760_EC_Cutscene_Actor_ActionSpeakLine_ActionSpeakLine.cpp
// FUNCTION: 0x007D9760
EC::Cutscene::Actor::ActionSpeakLine::~ActionSpeakLine()
{
    FacialAnimation::FacialAnimationPlayer *fap = actor->GetFacialAnimationPlayer();
    if (fap != 0)
    {
        fap->StopAnimation(false, actor->player->playedThrough == false);
        if (actor->player->skipped != false)
        {
            fap->CancelFadeOut();
        }
    }
    if (voiceEvent != 0)
    {
        if (actor->player->skipped == false)
        {
            voiceEvent->PinProject(true);
            voiceEvent = 0;
        }
        else
        {
            voiceEvent->FreeEvent();
            SoundEventInstance *s = voiceEvent;
            if (s != 0)
            {
                delete s;
                voiceEvent = 0;
            }
        }
    }
    FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
    mgr->UnloadAnimSet(&facialAnimSetName);
    if (actor->player->state == 3 && g_clientExoApp != 0)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        ClearCutsceneSubtitle(gmc, text);
    }
    isSpeaking = 0;
    playbackAttempted = 0;
}

// From
// src/Conversation/0x007D98D0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007D98D0
EC::Cutscene::Actor::ActionAnimateFace::~ActionAnimateFace()
{
    EC::Cutscene::FacialAnimationPlayer *p = actor->GetFacialAnimationPlayer();
    if (p != 0)
    {
        p->StopAnimation(0, actor->player->playedThrough == false);
        if (actor->player->skipped != false)
        {
            p->CancelFadeOut();
        }
    }
    FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
    m->UnloadAnimSet(&wsA);
    field_0x60 = 0;
}

// FUNCTION: 0x007D99B0
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::ParameterSet(ParameterValue parameter)
{
    char buffer[sizeof(parameter)];
    memcpy(buffer, &parameter, sizeof(parameter));
    memcpy(&value, buffer, sizeof(value));
}

// FUNCTION: 0x007D9A80
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::~ParameterSet()
{
}

// From src/Core/0x007D9FF0_Elem16_operator.cpp
// FUNCTION: 0x007D9FF0
Elem16 &Elem16::operator=(const Elem16 &other)
{
    list0 = other.list0;
    d = other.d;
    return *this;
}

template <class T> static __forceinline bool CallVectorEmpty(const std::vector<T> *v)
{
    __pragma(inline_depth(0)) bool b = v->empty();
    __pragma(inline_depth()) return b;
}

// FUNCTION: 0x007DA0F0
void CutscenePlayer::CollectStepTimes(float prevTime, std::vector<float> &outTimes)
{
    for (unsigned i = 0; i < actors.size(); ++i)
        actors[i]->CollectStepTimes(clock - prevTime, clock, outTimes);
    std::sort(outTimes.begin(), outTimes.end(), std::less<float>());

    bool append = CallVectorEmpty(&outTimes);
    if (append)
    {
        if (append)
            outTimes.push_back(clock);
        return;
    }
    append = static_cast<ECBase::ECDynArray<float> *>(&outTimes)->Back() + 0.0001 < clock;
    if (append)
        outTimes.push_back(clock);
}

// From src/Conversation/0x007DA1E0_EC_Cutscene_Actor_Advance.cpp
// FUNCTION: 0x007DA1E0
void EC::Cutscene::Actor::Advance(float dt, float t, bool flag)
{
    animationWeightSum = 0.0f;
    hasClipTravelTransform = 0;
    __declspec(align(16)) Math::Vector4f zero;
    *(volatile float *)&zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    *(__m128 *)&clipTravelPosition = *(__m128 *)&zero;
    float *pf = (float *)Math::VectorUA4f::UnitW();
    clipTravelOrientation.x = pf[0];
    int curCat = -1;
    clipTravelOrientation.y = pf[1];
    clipTravelOrientation.z = pf[2];
    *(volatile float *)&clipTravelOrientation.w = pf[3];
    int tgt = *(volatile int *)&crustTarget;
    realignWanted = false;
    realignSkipsToleranceTest = false;
    realignForced = false;
    if (tgt != -1 && !crustApplied)
    {
        Actor *actor = (Actor *)player->FindActorById(tgt);
        if (actor != 0)
        {
            Graphics::IBaseObject *selfH = GetModelHandle();
            Graphics::IBaseObject *actH = actor->GetModelHandle();
            if (selfH != 0 && actH != 0)
            {
                bool r = actH->AttachEffectObject(selfH);
                crustApplied = r;
                if (r)
                {
                    actH->BindEmittersToPhysics(selfH);
                    actor->crustActorIds.push_back(actorId);
                }
            }
        }
    }
    if (crustApplied)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
            h->SetFlagBits(1);
    }
    unsigned idx = 0;
    for (;;)
    {
        Action **p = actions.RawFirst();
        if (idx >= actions.size())
        {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action *cur = actions[idx];
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (actions[idx]->start <= t + 0.0001)
        {
            if (actions[idx]->stop >= t - 0.0001)
            {
                if (!flag)
                {
                    // Advance tests the low return byte from virtual slot 0x18.
                    if (actions[idx]->vf18())
                        goto next;
                }
                Action *a = actions[idx];
                float tLocal = t - actions[idx]->start;
                a->Update(dt, tLocal);
                actions[idx]->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}

// FUNCTION: 0x007DA4F0
bool EC::Cutscene::Actor::SnapToWalkmesh(float *position)
{
    if (TraceGroundHeight(position, 2.0f))
        return true;
    return TraceGroundHeight(position, 100000.0f);
}

// From src/Conversation/0x007DA530_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007DA530 EC::Cutscene::Actor::Action::Action
// Emit the out-of-line constructor in the standalone class object.
void ConstructCutsceneAction(void *storage, Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
{
    new (storage) EC::Cutscene::Actor::Action(reader, actor);
}

// From
// src/Conversation/0x007DA670_EC_Cutscene_Actor_ActionSound_ActionSound.cpp
// FUNCTION: 0x007DA670
EC::Cutscene::Actor::ActionSound::ActionSound(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : Action(reader, actor)
{
    unk28 = 0;
    unk48 = 0;
    unk2C = reader->ReadWStringById(0x1626, ECBase::ECString());
    if (unk2C.size() != 0)
    {
        ECBase::ECString sub = unk2C.CheckedSubstring(0, unk2C.find(L'/', 0));
        this->actor->player->LoadSoundProject(sub);
        unk28 = new SoundEventInstance();
        if (!unk28->Resolve(unk2C, false, false, 0) && unk28 != 0)
        {
            delete unk28;
            unk28 = 0;
        }
        if (unk28 != 0)
        {
            this->actor->soundEmitter.AttachInstance(unk28);
        }
    }
}

// From
// src/Conversation/0x007DA820_EC_Cutscene_Actor_ActionHeadtracking_ActionHeadtracking.cpp
// FUNCTION: 0x007DA820
EC::Cutscene::Actor::ActionHeadtracking::ActionHeadtracking(Gff4::StructReader *reader, void *actor)
    : EC::Cutscene::Actor::Action(reader, static_cast<Actor *>(actor))
{
    Gff4::TemplateView buf;
    union {
        float f;
        unsigned int u;
        unsigned char c;
    } slot;
    slot.f = 1.0f;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15f5);
    this->field_0x2C = reader->ReadFloat(field, &slot.f);
    slot.u = 0xffffffff;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15f4);
    this->field_0x28 = reader->ReadDword(field, &slot.u);
    slot.c = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15fc);
    unsigned char b0 = reader->ReadByte(field, &slot.c);
    this->field_0x30 = b0 != 0;
    slot.c = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15fd);
    unsigned char b1 = reader->ReadByte(field, &slot.c);
    this->field_0x34 = 0.0f;
    this->field_0x31 = b1 != 0;
}

// From
// src/Conversation/0x007DA950_EC_Cutscene_Actor_ActionMoveSpline_ActionMoveSpline.cpp
// FUNCTION: 0x007DA950
EC::Cutscene::Actor::ActionMoveSpline::ActionMoveSpline(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// From
// src/Conversation/0x007DA970_EC_Cutscene_Actor_ActionRotate_ActionRotate.cpp
// FUNCTION: 0x007DA970
EC::Cutscene::Actor::ActionRotate::ActionRotate(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// FUNCTION: 0x007DA990
EC::Cutscene::Actor::ActionShake::ActionShake(Gff4::StructReader *reader, EC::Cutscene::Actor *actor)
    : Action(reader, actor), noiseTables(0)
{
    shakeType = ReadByteById(reader, 0x15e0, 0);
    noiseSeed = ReadDwordById(reader, 0x15e3, 0);
    noiseFrequency = ReadFloatById(reader, 0x15e4, 0.0f);
    noiseType = ReadByteById(reader, 0x15e5, 0);
    noiseCorrelated = ReadByteById(reader, 0x15e6, 0) != 0;
    noiseRoughness = ReadFloatById(reader, 0x15e7, 0.0f);
    rampIn = ReadFloatById(reader, 0x15e8, 0.0f);
    rampOut = ReadFloatById(reader, 0x15e9, 0.0f);
    noiseTables.resize(curves.size());
    unsigned int i = 0;
    for (;;)
    {
        unsigned int n = curves.size();
        if (i >= n)
            break;
        unsigned int count;
        CutsceneShake_MakeNoise(start, stop, noiseSeed, noiseFrequency, noiseType, noiseCorrelated, noiseRoughness,
                                rampIn, rampOut, CurveTable(i), &count);
        for (int j = 0; j < (int)count; ++j)
        {
            float *p = *CurveTable(i) + j;
            *p = EvalCurve(i, (float)j * 0.01f) * *p;
        }
        ++i;
    }
}

// From
// src/Conversation/0x007DACA0_EC_Cutscene_Actor_ActionCameraFOV_ActionCameraFOV.cpp
// FUNCTION: 0x007DACA0
EC::Cutscene::Actor::ActionCameraFOV::ActionCameraFOV(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// From
// src/Conversation/0x007DACC0_EC_Cutscene_Actor_ActionLightRadius_ActionLightRadius.cpp
// FUNCTION: 0x007DACC0
EC::Cutscene::Actor::ActionLightRadius::ActionLightRadius(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// From
// src/Conversation/0x007DACE0_EC_Cutscene_Actor_ActionLightIntensity_ActionLightIntensity.cpp
// FUNCTION: 0x007DACE0
EC::Cutscene::Actor::ActionLightIntensity::ActionLightIntensity(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// From
// src/Conversation/0x007DAD00_EC_Cutscene_Actor_ActionLightColor_ActionLightColor.cpp
// FUNCTION: 0x007DAD00
EC::Cutscene::Actor::ActionLightColor::ActionLightColor(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// FUNCTION: 0x007DAD20
EC::Cutscene::Actor::ActionPlayAnimation::ActionPlayAnimation(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), isOverrideOrAdditive(0), sampledTimeScale(0.0f), arr70(0), arr78(0),
      extendedGadApplied(false), gad(0.0f, 0.0f, 0.0f)
{
    union {
        double time;
        const wchar_t *name;
        struct
        {
            unsigned char *data;
            unsigned offset;
        } listPtr;
    } fallback;
    Gff4::ImageView image;
    Gff4::ListReader list;
    appliedGadRotation.x = 0.0f;
    appliedGadRotation.y = 0.0f;
    appliedGadRotation.z = 0.0f;
    appliedGadRotation.w = 1.0f;
    {
        const wchar_t *s = 0;
        gadPositionData = 0;
        gadPositionListOffset = (unsigned int)-1;
        gadRotationData = 0;
        gadRotationListOffset = (unsigned int)-1;
        clipTimeSampleData = 0;
        clipTimeSampleListOffset = -1;
        void *field = reader->GetTemplateView().FindFieldById(0x1518);
        name28.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &s)));
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151a);
        clipTimeScale = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151b);
        clipTimeOffset = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151f);
        sampledTimeScale = reader->ReadFloat(field, &f);
    }
    {
        void *field = reader->GetTemplateView().FindFieldById(0x1520);
        reader->MakeListReader(&fallback.listPtr, field);
        gadPositionData = fallback.listPtr.data;
        gadPositionListOffset = fallback.listPtr.offset;
    }
    {
        void *field = reader->GetTemplateView().FindFieldById(0x1521);
        reader->MakeListReader(&fallback.listPtr, field);
        gadRotationData = fallback.listPtr.data;
        gadRotationListOffset = fallback.listPtr.offset;
    }
    {
        void *field = reader->GetTemplateView().FindFieldById(0x1524);
        reader->MakeListReader(&fallback.listPtr, field);
        clipTimeSampleData = fallback.listPtr.data;
        clipTimeSampleListOffset = static_cast<int>(fallback.listPtr.offset);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x151d);
        appliesGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1522);
        blendsGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1523);
        extendsGadAtEnd = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1525);
        includeInExtendedGadOrientation = reader->ReadByte(field, &b) != 0;
    }
    if (appliesGad && sampledTimeScale > 0.0f)
        sampledTimeScale = 0.0f;
    Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
        Animation::AnimationManager::Get()->GetTree(actor->player->blendtree);
    if (tree.target)
    {
        int node = tree.Get()->FindEntryIndex(name28.c_str());
        if (node != -1)
            name44.Assign(static_cast<const wchar_t *>(tree.Get()->GetNodeClipName(node)));
    }
    isOverrideOrAdditive = (Animation::AnimationManager::Get()->IsOverride(name44) ||
                            Animation::AnimationManager::Get()->IsAdditive(name44))
                               ? 1
                               : 0;
    ++actor->playAnimationCount;
    if (!name44.empty())
    {
        ECBase::ECString path(name44);
        ReplaceExtension(path, L".ani", L".evt");
        Resources resource = Resources::Find(path, DAT_00AF046C);
        if (resource.resource)
        {
            unsigned size = resource.Size();
            image.data = resource.Data();
            image.size = size;
            if (image.IsValid())
            {
                Gff4::StructReader root;
                image.GetRootStructReader(&root);
                root.ReadListById(&list, 0xfb4);
                if (list.first)
                {
                    arr70.Resize(*list.first);
                    arr78.Resize(list.first ? *list.first : 0);
                    for (unsigned i = 0; i < (list.first ? *list.first : 0); ++i)
                    {
                        Gff4::StructReader item;
                        Assign(item, list.GetStructElement(i), fallback.time);
                        void *time = item.GetTemplateView().GetFieldByIndex(0);
                        double value = item.ReadDouble(time, &fallback.time);
                        EmitterTime(arr70, i) = value;
                        fallback.name = 0;
                        void *emitter = item.GetTemplateView().GetFieldByIndex(3);
                        StringAt(arr78, i) =
                            ECBase::ECString(static_cast<const wchar_t *>(item.ReadStringPtr(emitter, &fallback.name)));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007DB400
void EC::Cutscene::Actor::ActionPlayAnimation::Update(float dt, float tLocal)
{
    ResetAppliedGad();
    float weight = static_cast<float>(EvalCurve(0, tLocal) / 100.0);
    if (weight < 0.0f)
        weight = 0.0f;
    else if (weight > 1.0f)
        weight = 1.0f;

    if (!isOverrideOrAdditive)
        actor->RemoveAnimationsNotCovering(start + tLocal);

    float clipTime = tLocal;
    float duration = stop - start;
    double lastTime = duration - 0.0010000000474974513;
    if (lastTime < clipTime)
    {
        clipTime = lastTime;
        if (clipTime < 0.0f)
            clipTime = 0.0f;
    }

    bool playing = false;
    for (unsigned int i = 0; i < actor->clipRecords.size(); ++i)
    {
        ClipRecord &record = actor->clipRecords[i];
        if (record.name == actor->player->blendtreeName && record.desc == name28)
        {
            playing = true;
            break;
        }
    }
    clipTime = clipTimeScale * clipTime + clipTimeOffset;
    if (sampledTimeScale > 0.0f)
    {
        static const double s_frameSeconds = 0.03333299979567528;
        int frame = static_cast<int>(tLocal / s_frameSeconds);
        float fraction = static_cast<float>(tLocal - s_frameSeconds * frame);
        clipTime = Gff4::ReadFloat(clipTimeSampleData, clipTimeSampleListOffset + 4 + frame * 4);
        float next = Gff4::ReadFloat(clipTimeSampleData, clipTimeSampleListOffset + 8 + frame * 4);
        float sample = (1.0f - fraction) * clipTime + next * fraction;
        clipTime = sampledTimeScale * sample + clipTimeOffset;
    }
    if (playing)
    {
        actor->SetAnimationWeight(&actor->player->blendtreeName, &name28, weight);
        actor->SetAnimationTime(&actor->player->blendtreeName, &name28, clipTime);
    }
    else
    {
        actor->AddAnimation(&actor->player->blendtreeName, &name28, clipTime);
        AddClip(actor->clipRecords, ClipRecord(actor->player->blendtreeName, name28, start, stop, this));
        actor->SetAnimationWeight(&actor->player->blendtreeName, &name28, weight);
    }
    actor->ResetModel();
    if (!isOverrideOrAdditive)
        actor->animationWeightSum += weight;
    if (appliesGad)
    {
        if (extendsGadAtEnd && tLocal > (stop - start) - 1e-05)
        {
            if (!extendedGadApplied)
            {
                AddExtendedGadAtEnd(weight);
                extendedGadApplied = true;
            }
        }
        else
        {
            ApplyGadStep(tLocal, weight);
        }
    }
    actor->DispatchMappedCreatureAnimationSounds();
    if (actor->model)
    {
        for (unsigned int i = 0; i < arr70.count; ++i)
        {
            if (clipTime == EmitterTime(arr70, i) ||
                (clipTime - EmitterTime(arr70, i) < dt && clipTime > EmitterTime(arr70, i)))
            {
                ECBase::ECString emitter(i >= arr78.count ? g_emptyWString : arr78.items[i]);
                if (!emitter.empty())
                    actor->model->TriggerEmitterBurst(emitter.c_str());
            }
        }
    }
}

// FUNCTION: 0x007DB900
EC::Cutscene::Actor::ActionLinkToActor::ActionLinkToActor(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    Gff4::StructReader *reader = gffStruct;
    actor = 0;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15fe);
    actorId = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15ff);
    field4C = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1604);
    flag49 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1605);
    flag48 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
}

// From
// src/Conversation/0x007DBA50_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBA50
EC::Cutscene::Actor::ActionChangeVisibility::ActionChangeVisibility(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    Gff4::TemplateView buf;
    unsigned int dflt = 0;
    *(unsigned char *)&actor = 0;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1630);
    unsigned char v = reader->ReadByte(field, (unsigned char *)&actor);
    this->visible = v != 0;
}

// From
// src/Conversation/0x007DBAE0_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBAE0
EC::Cutscene::Actor::ActionChangeVisibility::~ActionChangeVisibility()
{
    this->Reset();
}

// FUNCTION: 0x007DBB60
EC::Cutscene::Actor::ActionFrameBufferEffect::ActionFrameBufferEffect(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), effect(0), addedToScreenList(0), keys(0), parameters(0)
{
    ECBase::ECString name(ReadName(*reader, 0x1591));
    ECBase::ECDynArray<Renderer::FrameBufferEffect *> loaded(0);
    Renderer::LoadFrameBufferEffects(name, &loaded);
    for (unsigned i = 0; i < loaded.size(); ++i)
    {
        Renderer::FrameBufferEffect *const *slot = loaded.RawFirst() + i;
        _ReadBarrier();
        Renderer::FrameBufferEffect *current = *slot;
        if (name == current->name)
        {
            effect = *(i < loaded.InlineSize() ? loaded.RawFirst() + i
                                               : &ECBase::ECDynArray<Renderer::FrameBufferEffect *>::s_default);
            loaded.RemoveAt(i);
            break;
        }
    }
    loaded.DeleteAll(false);
    if (effect)
    {
        ParameterSet params((ParameterValue()));
        Gff4::ListReader list = ReadParameters(*reader);
        for (unsigned i = 0; i < (list.first ? *list.first : 0); ++i)
        {
            struct
            {
                Gff4::TemplateView channel, scalarCurve, value, vectorCurve, name;
            } views;
            Gff4::StructReader item = list.GetStructElement(i);
            union {
                const wchar_t *name;
                float value;
            } input;
            input.name = 0;
            Gff4::Field *field = item.GetTemplateView(&views.name)->FindFieldById(0x1593);
            ECBase::ECString resourceName(static_cast<const wchar_t *>(item.ReadStringPtr(field, &input.name)));
            input.value = 0.0f;
            field = item.GetTemplateView(&views.value)->FindFieldById(0x1594);
            input.value = item.ReadFloat(field, &input.value);
            Renderer::FrameBufferResource *resource = effect->FindResource(&resourceName);
            if (!resource)
                continue;
            unsigned char zero;
            switch (resource->kind)
            {
            case 4: {
                zero = 0;
                field = item.GetTemplateView(&views.channel)->FindFieldById(0x1596);
                unsigned char channel = item.ReadByte(field, &zero);
                if (channel <= 3)
                {
                    ParameterValue *__restrict p = &params.parameters[resourceName];
                    p->target = dynamic_cast<Renderer::FBVector4fResource *>(resource);
                    p->v[static_cast<signed char>(channel)] = input.value;
                    zero = 0;
                    field = item.GetTemplateView(&views.vectorCurve)->FindFieldById(0x1595);
                    p->curve[static_cast<signed char>(channel)] = item.ReadByte(field, &zero);
                }
                break;
            }
            case 3: {
                Key p;
                p.res = dynamic_cast<Renderer::FBFloat32Resource *>(resource);
                p.def = input.value;
                zero = 0;
                field = item.GetTemplateView(&views.scalarCurve)->FindFieldById(0x1595);
                p.curve = item.ReadByte(field, &zero);
                keys.push_back(p);
                break;
            }
            }
        }
        WStringMap<ParameterValue>::Iterator it;
        if (params.parameters.size() != 0)
        {
            it.it = params.parameters.begin();
            it.valid = true;
            do
            {
                parameters.push_back(it.valid ? it.it->second : params.value);
                if (it.valid)
                {
                    ++it.it;
                    if (it.it == params.parameters.end())
                        it.valid = false;
                }
            } while (it.valid);
        }
        {
            ECBase::ECString timeName(L"Time");
            timeResource = effect->FindResource(&timeName);
        }
        if (timeResource && timeResource->kind == 5)
            static_cast<Renderer::FBEclipseResource *>(timeResource)->held = true;
        effect->SetEnabled(true);
    }
    else
    {
        effect = 0;
    }
}

// FUNCTION: 0x007DC0D0
EC::Cutscene::Actor::ActionSpeakLine::ActionSpeakLine(Gff4::StructReader *reader, Actor *owner) : Action(reader, owner)
{
    reader->GetLocalisedString(0x16, LocString()).CopyTo(&text);
    const wchar_t *projectName;
    Gff4::TemplateView view;
    {
        const wchar_t *defaultName;
        facialAnimSetName.Assign(ReadSpeakLineName(reader, 0x15ba, defaultName, view));
        projectName = ReadSpeakLineName(reader, 0x15bb, defaultName, view);
    }
    ECBase::ECString project(projectName);
    Gff4::Field *line;
    {
        unsigned char defaultByte;
        Gff4::TemplateView flagsView;
        line = reader->GetTemplateView(&flagsView)->FindFieldById(0x16);
        playbackAttempted = 0;
        isSpeaking = 0;
        voiceWasPlaying = 0;
        defaultByte = 0;
        Gff4::Field *byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bc);
        unk68 = reader->ReadByte(byte, &defaultByte);
        defaultByte = 0;
        byte = reader->GetTemplateView(&flagsView)->FindFieldById(0x15bd);
        isTextOnly = reader->ReadByte(byte, &defaultByte) != 0;
        voiceEvent = 0;
    }
    if (!isTextOnly)
    {
        actor->player->LoadSoundProject(project);
        ECBase::ECString path;
        if (line)
        {
            Conversation::BuildVoiceOverName(text.stringId, project, &path, &facialAnimGroupName);
            facialAnimSetName = facialAnimGroupName;
        }
        if (!path.empty())
        {
            voiceEvent = new SoundEventInstance;
            if (!voiceEvent->Resolve(path, false, false, 0) && voiceEvent)
            {
                delete voiceEvent;
                voiceEvent = 0;
            }
        }
        if (voiceEvent)
            actor->soundEmitter.AttachInstance(voiceEvent);
        if (!facialAnimSetName.empty() && !facialAnimGroupName.empty())
            FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(&facialAnimSetName);
    }
    stop = 1e10f;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionSpeakLine::vf18()
{
    return 1;
}

// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void *reader, void *actor)
    : EC::Cutscene::Actor::Action((Gff4::StructReader *)reader, (EC::Cutscene::Actor *)actor)
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    actor = "";
    Gff4::StructReader *r = (Gff4::StructReader *)reader;
    Gff4::TemplateView buf;
    void *fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(1);
    wchar_t *s = (wchar_t *)r->ReadStringPtr(fld, &actor);
    name.Assign(s);
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char *)&actor);
    flag44 = b != 0; // isDefaultStageCamera
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char *)&actor);
    flag45 = b != 0; // isHenchmanStageCamera
    fov = 60.0f;
    flag46 = 0;
}

// FUNCTION: 0x007DC580
EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    Gff4::TemplateView buf;
    Gff4::StructReader *sr = gffStruct;
    this->field_0x70[0] = 0.0f;
    this->field_0x70[1] = 0.0f;
    this->field_0x70[2] = 0.0f;
    this->field_0x80[0] = 0.0f;
    this->field_0x80[1] = 0.0f;
    this->field_0x80[2] = 0.0f;
    this->field_0x8C = 1.0f;
    *(const wchar_t **)&actor = L"";
    void *field = ((Gff4::TemplateView *)sr->GetTemplateView(&buf))->FindFieldById(1);
    field_0x28.Assign((const wchar_t *)sr->ReadStringPtr(field, &actor));
    *(const wchar_t **)&actor = L"";
    field = ((Gff4::TemplateView *)sr->GetTemplateView(&buf))->FindFieldById(0x15cc);
    field_0x44.Assign((const wchar_t *)sr->ReadStringPtr(field, &actor));
    this->field_0x60 = 0;
}

// FUNCTION: 0x007DC690 EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace
void EmitActionJumpToPlaceDestructor(EC::Cutscene::Actor::ActionJumpToPlace *action)
{
    action->EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace();
}

// FUNCTION: 0x007DC720
void EC::Cutscene::Actor::ActionJumpToPlace::Update(float dt, float tLocal)
{
    if (!field_0x60)
    {
        CutscenePlayer *player = actor->player;
        _ReadBarrier();
        Stage &stage = *PLAYER_STAGE(player);
        if (reinterpret_cast<const Gff4::ImageView &>(stage).IsValid())
        {
            Math::Vector4f &position = *reinterpret_cast<Math::Vector4f *>(field_0x70);
            Quaternion &orientation = *reinterpret_cast<Quaternion *>(field_0x80);
            Math::Vector4f direction;
            __declspec(align(16)) Quaternion rotation;
            if (stage.GetPlacePose(&field_0x28, &position.x, &orientation.x) && !field_0x44.empty())
            {
                bool gotTarget = false;
                {
                    Math::Vector4f target(0.0f, 0.0f, 0.0f);
                    if (PLAYER_STAGE(actor->player)->GetPlacePose(&field_0x44, &target.x, &direction.x))
                    {
                        direction.v = _mm_sub_ps(target.v, position.v);
                        gotTarget = true;
                    }
                }
                if (gotTarget)
                {
                    Math::Vector4f axis(0.0f, 0.0f, 1.0f);
                    const float angle = static_cast<float>(
                        Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&direction)) * 0.017453279346227646);
                    Quaternion *facing = rotation.FromAxisAngle(&axis.x, angle);
                    reinterpret_cast<Math::VectorUA4f *>(&orientation)
                        ->Math::VectorUA4f::VectorUA4f(*reinterpret_cast<const Math::Vector4f *>(facing));
                }
            }

            CutscenePlayer *current = actor->player;
            Vector3 *rotated =
                Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotation), &current->stageOrientation,
                                         reinterpret_cast<const Vector3 *>(&position));
            position.v = _mm_add_ps(_mm_load_ps(&rotated->x), current->stagePosition.v);
            actor->SnapToWalkmesh(&position.x);
        }
        field_0x60 = 1;
    }
    actor->SetModelPlace(reinterpret_cast<Math::Vector4f *>(field_0x70), true);
    actor->SetStageLocalOrientation(*reinterpret_cast<const Quaternion *>(field_0x80), true);
}

// From src/Conversation/0x007DC890_EC_Cutscene_Actor_Action_GetGroundDelta.cpp
// FUNCTION: 0x007DC890
float EC::Cutscene::Actor::Action::GetGroundDelta(void *placePosition)
{
    Math::Vector4f *sp = &actor->player->stagePosition;
    AxisVector3 place;
    AxisVector3 rot;
    Vector3 *pp = (Vector3 *)actor->GetStagePlacePosition(&place, placePosition);
    Math::Vector4f *r =
        (Math::Vector4f *)Quaternion::RotateVector((Vector3 *)&rot, &actor->player->stageOrientation, pp);
    *(__m128 *)&place = _mm_add_ps(r->v, sp->v);
    rot.x = place.x;
    rot.y = place.y;
    rot.z = place.z;
    if (actor->SnapToWalkmesh(&rot.x))
    {
        return rot.z - place.z;
    }
    return 0.0f;
}

// From
// src/Conversation/0x007DC940_EC_Cutscene_Actor_ActionMakeActiveCamera_ActionMakeActiveCamera.cpp
// FUNCTION: 0x007DC940
EC::Cutscene::Actor::ActionMakeActiveCamera::ActionMakeActiveCamera(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    TemplateViewHolder buf;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    actor = (void *)0xffffffff;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15ea);
    this->field_0x28 = reader->ReadDword(field, (unsigned int *)&actor);
}

// From
// src/Conversation/0x007DC9D0_EC_Cutscene_Actor_ActionTogglePhysics_ActionTogglePhysics.cpp
// FUNCTION: 0x007DC9D0
EC::Cutscene::Actor::ActionTogglePhysics::ActionTogglePhysics(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    unsigned char defaultValue = 0;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    Gff4::TemplateView view;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1644);
    unsigned char v = reader->ReadByte(field, (unsigned char *)&defaultValue);
    this->field_0x28 = (v != 0);
}

// From
// src/Conversation/0x007DCA60_EC_Cutscene_Actor_ActionSetGore_ActionSetGore.cpp
// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    TemplateBuf buf;
    float dflt = 0.0f;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1676);
    unk28 = reader->ReadFloat(field, &dflt);
}

// From
// src/Conversation/0x007DCAF0_EC_Cutscene_Actor_ActionSetFog_ActionSetFog.cpp
// FUNCTION: 0x007DCAF0
EC::Cutscene::Actor::ActionSetFog::ActionSetFog(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    __declspec(align(16)) struct Local
    {
        Gff4::TemplateRef vec;
        Gff4::TemplateRef ref;
    } local;
    __declspec(align(16)) struct Vec3F
    {
        float x, y, z, w;
    } def;
    float d;
    unsigned char flag;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    flag = 0;
    void *field = reader->GetTemplateView(&local.vec)->FindFieldById(0xc60);
    field_0x28 = reader->ReadByte(field, &flag) != 0;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    reader->ReadFloatVector3(&local.vec, reader->GetTemplateView(&local.ref)->FindFieldById(0x5801), (float *)&def);
    fog.value = *(__m128 *)&local.vec;
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5802);
    field_0x40 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5803);
    field_0x44 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5804);
    field_0x48 = reader->ReadFloat(field, &d);
}

// From
// src/Conversation/0x007DCC60_EC_Cutscene_Actor_ActionSkipMarker_ActionSkipMarker.cpp
// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(void *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), actor)
{
    if (actor->player->runTime == 0.0f || actor->player->runTime > start)
    {
        actor->player->skipMarkers.push_back(start);
        std::vector<float> &keys = actor->player->skipMarkers;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}

// From
// src/Conversation/0x007DCD30_EC_Cutscene_Actor_ActionSnapToWalkmesh_ActionSnapToWalkmesh.cpp
// FUNCTION: 0x007DCD30
EC::Cutscene::Actor::ActionSnapToWalkmesh::ActionSnapToWalkmesh(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// From
// src/Conversation/0x007DCD50_EC_Cutscene_Actor_ActionSnapToWalkmesh_Update.cpp
// FUNCTION: 0x007DCD50
void EC::Cutscene::Actor::ActionSnapToWalkmesh::Update(float dt, float tLocal)
{
    Math::Vector4f base, stage, delta;
    {
        Math::Vector4f pos = actor->GetPosition();
        if (!actor->SnapToWalkmesh(&pos.x))
            return;

        base.x = actor->basePosition.x;
        base.y = actor->basePosition.y;
        base.z = actor->basePosition.z;
        actor->GetStageLocalPosition(&stage.x);
        delta = pos - actor->GetPosition();
    }

    Place(actor, base + delta, 1);
    Place(actor, stage + delta, 0);
}

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}

// FUNCTION: 0x007DCE30 EC::Cutscene::Actor::ActionLightIntensity::`scalar deleting destructor'

// From
// src/Conversation/0x007DCE50_EC_Cutscene_Actor_ActionDrawWeapon_ActionDrawWeapon.cpp
// FUNCTION: 0x007DCE50
EC::Cutscene::Actor::ActionDrawWeapon::ActionDrawWeapon(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    struct View
    {
        int v[4];
    } view;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    unsigned char def = 0;
    void *f1 = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1662);
    unsigned char a = reader->ReadByte(f1, &def);
    unk28 = a != 0;
    def = 0;
    void *f2 = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1663);
    unsigned char b = reader->ReadByte(f2, &def);
    unk29 = b != 0;
}

// From
// src/Conversation/0x007DCF20_EC_Cutscene_Actor_ActionPlayMovie_ActionPlayMovie.cpp
// FUNCTION: 0x007DCF20
EC::Cutscene::Actor::ActionPlayMovie::ActionPlayMovie(void *reader, void *actorArg)
    : Action(static_cast<Gff4::StructReader *>(reader), static_cast<Actor *>(actorArg))
{
    actorArg = (void *)L"";
    {
        WStrBuf local;
        void *field =
            ((Gff4::TemplateView *)((Gff4::StructReader *)reader)->GetTemplateView(&local))->FindFieldById(0x166c);
        void *str = ((Gff4::StructReader *)reader)->ReadStringPtr(field, &actorArg);
        path.Assign((const wchar_t *)str);
    }
    if (static_cast<int>(path.find((wchar_t)0x2e, 0)) < 0)
    {
        path = path + L".bik";
    }
    if (static_cast<int>(path.find((wchar_t)0x3a, 0)) < 0)
    {
        ECResMan::Manager()->ResolveFilePath(&path);
    }
    if (actor->player->state != 5)
    {
        Graphics::IMoviePlayer *m = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
        m->Preload(&path);
    }
    unk44 = 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionPlayMovie::vf18()
{
    return 1;
}

// FUNCTION: 0x007DD050 EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera
void EmitActionJumpToCameraDestructor(EC::Cutscene::Actor::ActionJumpToCamera *action)
{
    action->EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera();
}

// From
// src/Conversation/0x007DD0D0_EC_Cutscene_Actor_ActionAutoAdjustHeight_ActionAutoAdjustHeight.cpp
// FUNCTION: 0x007DD0D0
EC::Cutscene::Actor::ActionAutoAdjustHeight::ActionAutoAdjustHeight(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    if (g_clientExoApp != 0)
    {
        CCParty *p = g_clientExoApp->GetParty();
        if (p != 0)
        {
            p = g_clientExoApp->GetParty();
            int id = p->leader.Get();
            CCCreature *c = g_clientExoApp->GetCreatureById(id);
            if (c != 0)
            {
                float h = c->GetHeight(false);
                Math::Vector4f tmp;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = (float)(h - 1.75);
                *(__m128 *)&data.field_0x30 = *(__m128 *)&tmp;
            }
        }
    }
}

// NONMATCHING: 2 bytes differ; canonical return-by-value Quaternion::FromYawPitchRoll swaps its temporary stack slot (-80) with results.rotated (-64)
// FUNCTION: 0x007E10A0
CutscenePlayer::~CutscenePlayer()
{
    struct __declspec(align(16))
    {
        Math::Vector4f facing, position;
        Vector3 forward;
        int pad0;
        Vector3 oldFacing;
        int pad1;
        Vector3 pitchFacing;
        int pad2;
        Vector3 oldPosition;
        int pad3;
        Vector3 yawFacing;
        int pad4;
        Quaternion orientation;
        Vector3 finalPos;
        int pad5;
        Vector3 placePosition;
        int pad6;
        Math::Vector4f restoreFacing;
        Math::Vector4f restorePosition;
    } vectors;
    struct __declspec(align(16)) VectorResults
    {
        Math::Vector4f rotated;
        Math::Vector4f normalized;
        Math::Vector4f facing;
        __forceinline VectorResults()
        {
        }
    };
    const VectorResults &temporaryResults = VectorResults();
    VectorResults &results = const_cast<VectorResults &>(temporaryResults);
    state = 7;
    unsigned int i = 0;
    while (i < actors.size())
    {
        actors[i]->Reset();
        ++i;
    }
    for (i = 0; i < actors.size(); ++i)
    {
        if (actors[i])
        {
            delete actors[i];
            actors[i] = 0;
        }
    }
    lodCurves.DeleteAll(false);
    unsigned int count = soundProjects.size();
    for (i = 0; i < count; ++i)
        SoundManager::Get()->UnloadProject(&soundProjects[i], 0);
    if (g_clientExoApp)
    {
        for (i = 0; i < bindRecords.size(); ++i)
        {
            BindRecord &record = bindRecords[i];
            CCObject *object = g_clientExoApp->GetObjectById(record.objectId);
            if (object)
            {
                object->notHeldByCutscene = true;
                CCCreature *creature = object->GetCreature();
                CCPlaceable *placeable = object->AsPlaceable();
                if (creature || placeable)
                {
                    if (savedScene)
                    {
                        object->ResetVisualState();
                        object->AddToScene(savedScene);
                    }
                    if (!record.putBack && !placeable)
                    {
                        vectors.position.v = object->position.v;
                        vectors.facing.v = object->orientation.v;
                        vectors.oldPosition.CopyXYZ(&record.position);
                        if (Vector3::Equals(reinterpret_cast<const Vector3 *>(&vectors.position), &vectors.oldPosition))
                        {
                            vectors.oldFacing.CopyXYZ(&record.facing);
                            if (Vector3::Equals(reinterpret_cast<const Vector3 *>(&vectors.facing), &vectors.oldFacing))
                            {
                                vectors.finalPos.CopyXYZ(&record.finalPos);
                                vectors.position.v = _mm_add_ps(
                                    stagePosition.v,
                                    Quaternion::RotateVector(&results.rotated, &stageOrientation, &vectors.finalPos)
                                        ->v);
                                Quaternion::Multiply(&vectors.orientation, stageOrientation, record.finalOri);
                                vectors.forward.x = 0.0f;
                                vectors.forward.y = 1.0f;
                                vectors.forward.z = 0.0f;
                                vectors.facing.v =
                                    Quaternion::RotateVector(&results.facing, &vectors.orientation, &vectors.forward)
                                        ->v;
                                vectors.facing.z = 0.0f;
                                vectors.facing.v = Vector3::Normalized(&results.normalized, &vectors.facing)->v;
                                object->SetPosition(&vectors.position, true);
                                object->SetOrientation(&vectors.facing.v);
                                if (creature && creature->Area())
                                {
                                    CCArea *creatureArea = creature->Area();
                                    creature->ReattachAreasOfEffect(&vectors.position,
                                                                    creatureArea->CGameObject_data.Get());
                                }
                                goto restored;
                            }
                        }
                        object->SetPosition(&vectors.position, true);
                    }
                    else
                    {
                        reinterpret_cast<Vector3 &>(vectors.restorePosition).CopyXYZ(&record.position);
                        object->SetPosition(&vectors.restorePosition, true);
                        reinterpret_cast<Vector3 &>(vectors.restoreFacing).CopyXYZ(&record.facing);
                        object->SetOrientation(&vectors.restoreFacing.v);
                    }
                restored:
                    object->SetModelRoom();
                    if (placeable)
                    {
                        vectors.placePosition.CopyXYZ(&record.position);
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->SetPlaceXYZ(&vectors.placePosition.x);
                        vectors.pitchFacing.CopyXYZ(&record.facing);
                        vectors.yawFacing.CopyXYZ(&record.facing);
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->SetOrientation(&Quaternion::FromYawPitchRoll(
                                Vector3::ToAngle(vectors.yawFacing), Vector3::Elevation(&vectors.pitchFacing), 0.0f));
                        static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                            ->AsAnimatable()
                            ->RemoveAllAnimationTrees();
                        for (std::vector<ECBase::ECString>::iterator it = record.animationTreeNames.begin();
                             it != record.animationTreeNames.end(); ++it)
                        {
                            Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                            Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
                                manager->GetTree(*it + L".anb");
                            if (tree.target)
                                static_cast<Graphics::IBaseObject *>(placeable->CCObject::GetCurrentModel())
                                    ->AsAnimatable()
                                    ->AddAnimationTree(tree);
                        }
                    }
                    UnbindObject(object);
                }
            }
        }
    }
    if (savedScene)
    {
        EclipseGame::Get()->SetCurrentScene(savedScene);
        savedScene = 0;
    }
    if (scene)
    {
        Renderer::LightManagerDefault *manager = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
        manager->useLightSubsets = true;
        manager->MarkLayoutChanged();
    }
    if (ownsScene)
    {
        EclipseGame::Get()->DestroyScene(scene);
        scene = 0;
    }
    if (area)
    {
        area->ResumeAfterCutscene();
        EC::ChunkManager *manager = area->chunkManager_658;
        if (manager)
        {
            manager->useViewers = true;
            manager->f580 = false;
        }
    }
    if (g_clientExoApp)
        g_clientExoApp->guiSystem->CloseScene(0x21);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = true;
    g_shadowRangeOverrideSq = savedShadowRangeSq;
    g_graphics->ClearCutsceneRunning();
}

// FUNCTION: 0x007E1910
void CutscenePlayer::Load(StructReader *reader, bool loadResources)
{
    unsigned char flagDefault;
    warmUp = 0;
    animatic.Assign(ReadText(reader, 0x1390, L""));
    if (!scene)
    {
        if (g_clientExoApp && g_clientExoApp->GetModule())
            area = g_clientExoApp->GetModule()->CurrentArea();
        if (area)
            scene = area->scene;
        if (!scene)
            scene = g_graphics->GetCurrentScene();
        if (ReadFlag(reader, 0x139b, 1, flagDefault))
        {
            if (!scene || !area)
            {
                state = 6;
                return;
            }
        }
        if (area)
            ReadFlag(reader, 0x139b, 1, flagDefault);
    }
    stageResRef.Assign(ReadText(reader, 0x1399, L""));
    {
        float zero = 0.0f;
        runTime = reader->ReadFloat(FieldById(reader, 5000), &zero);
    }
    if (!EclipseGame::Get() || EclipseGame::Get()->captureFrameRate == 0.0f)
    {
        unsigned frameRate = 30;
        fps = static_cast<float>(reader->ReadDword(FieldById(reader, 5016), &frameRate));
    }
    lastFrame = static_cast<int>(fps * runTime);
    endScript.Assign(ReadText(reader, 5001, L""));
    blendtree = reader->ReadWStringById(5007, L"");
    if (blendtree.size() > 4)
        blendtreeName = blendtree.Left(blendtree.size() - 4);

    if (loadResources)
    {
        StructReader::ListPointer list;
        reader->MakeListReader(&list, FieldById(reader, 0x13ec));
        unsigned i = 0;
        char *data = list.data;
        unsigned offset = list.offset + 4;
        for (; i < PreloadCount(data, list.offset); ++i, offset += 4, data = list.data)
        {
            const wchar_t *filename = static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(data, offset));
            Resources handle = Resources::FindNoWait(filename, DAT_00AF0468);
            if (handle.resource)
            {
                preloads.push_back(handle);
            }
            else
            {
                ECString resourceName(filename);
                handle = Resources::FindNoWait(resourceName + L".xml", DAT_00AF0468);
                if (handle.resource)
                    preloads.push_back(handle);
            }
        }
    }

    Gff4::ListReader actorList = ReadList(reader, 0x1450);
    for (unsigned i = 0; i < (actorList.first ? *actorList.first : 0); ++i)
    {
        StructReader actor = actorList.GetStructElement(i);
        if (actor.dataPtr)
            AddActor(&actor);
    }
    {
        Gff4::ListReader curves = ReadCurveList(reader, 0x1393);
        lodCurves.resize(curves.first ? *curves.first : 0);
        for (unsigned i = 0; i < (curves.first ? *curves.first : 0); ++i)
            lodCurves[i] = new EC::Cutscene::Curve(&curves.GetStructElement(i));
    }
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        Math::Vector4f position;
        reader->ReadFloatVector3(&position, FieldById(reader, 0x1396), &origin.x);
        lodOriginPos.v = position.v;
        Quaternion ori;
        lodOriginOri = *static_cast<Quaternion *>(
            reader->ReadFloatVector4ById(&ori, 0x1397, const_cast<Math::VectorUA4f *>(Math::VectorUA4f::UnitW())));
    }
    henchmanActions = ReadActionList(reader, 0x13bb);
    henchmanTag = reader->ReadWStringById(0x13ba, ECString());
    animSoundEvents = ReadFlag(reader, 0x1394, 1, flagDefault);
    playUntilVoCompletes = ReadFlag(reader, 0x139a, 0, flagDefault);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = ReadFlag(reader, 0x1395, 1, flagDefault);
    savedShadowRangeSq = g_shadowRangeOverrideSq;
    float range = ReadReal(reader, 0x139c, 30.0f);
    if (range > 0.0f)
        g_shadowRangeOverrideSq = range * range;
    lightOcclusion = ReadFlag(reader, 0x139d, 0, flagDefault);
    state = 0;
}

// FUNCTION: 0x007E0D20
void *CutscenePlayer::AddActor(void *gff4Struct)
{
    EC::Cutscene::Actor *actor = 0;
    actor = new EC::Cutscene::Actor(static_cast<Gff4::StructReader *>(gff4Struct), this);
    if (actor->actorId != -1)
    {
        actors.push_back(actor);
        return actor;
    }
    gff4Struct = actor;
    delete actor;
    return 0;
}

// FUNCTION: 0x007DFC60
EC::Cutscene::Actor::Actor(Gff4::StructReader *r, CutscenePlayer *p)
    : actorId(-1), room(-1), travelSlope(0.0f, 0.0f, 0.0f), cameraTarget(-1), cameraTargetActor(0),
      basePosition(0.0f, 0.0f, 0.0f), baseOrientation(0, 0, 0, 1), position(0.0f, 0.0f, 0.0f), orientation(0, 0, 0, 1),
      stepStartPosition(0.0f, 0.0f, 0.0f), originPos(0.0f, 0.0f, 0.0f), originOri(0, 0, 0, 1),
      finalPos(0.0f, 0.0f, 0.0f), finalOri(0, 0, 0, 1), clipTravelPosition(0.0f, 0.0f, 0.0f),
      clipTravelOrientation(0, 0, 0, 1), player(p), model(0), member168(Multithreading::SynchSafePointer<int>(0)),
      playAnimationCount(0), bound(false), modelNotOwned(false), boundPlaceableId(-1), mappedCreatureId(-1),
      assembledEntity(0), appearanceType(0xffff), treeName(player->blendtreeName), poseTimeIn(0.0f),
      transitionLength(0.0f), posePlaying(false), transitionPlaying(false), previousPosePlaying(false),
      followerRuleApplied(false), followerEntryFound(false), bindRecord(0), crustActorIds(0), crustApplied(false),
      modelScale(1.0f), lightSubsetCell(-2), actions(0), clipRecords(0), blendList(0), extendedList(0)
{
    struct ReaderLocals
    {
        union {
            float qdef[4];
            int view2[4];
            int list[3];
        };
        union {
            float def[3];
            Gff4::GenericRef ref;
        };
        union {
            int view[4];
            __declspec(align(16)) float out[4];
        };
    } locals;
    Gff4::StructReader &action = *reinterpret_cast<Gff4::StructReader *>(locals.view);
    {
        union {
            const wchar_t *s;
            unsigned d;
            float f;
            unsigned i;
        };
        unsigned char b;
        s = L"";
        void *field;
        field = r->GetTemplateView(locals.view)->FindFieldById(2);
        name.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1451);
        actorId = r->ReadDword(field, &d);
        b = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1467);
        master = r->ReadByte(field, &b) != 0;
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1452);
        modelResRef.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1458);
        creatureResRef.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1460);
        mappingTag.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        b = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1464);
        mappingRequired = r->ReadByte(field, &b) != 0;
        locals.def[0] = 0.0f;
        locals.def[1] = 0.0f;
        locals.def[2] = 0.0f;
        r->ReadFloatVector3(locals.out, r->GetTemplateView(locals.view2)->FindFieldById(0x145e), locals.def);
        *(__m128 *)&originPos = *(__m128 *)locals.out;
        locals.qdef[0] = 0.0f;
        locals.qdef[1] = 0.0f;
        locals.qdef[2] = 0.0f;
        locals.qdef[3] = 1.0f;
        float *__restrict q = (float *)r->ReadFloatVector4ById(locals.out, 0x145f, static_cast<void *>(locals.qdef));
        originOri.x = q[0];
        originOri.y = q[1];
        originOri.z = q[2];
        originOri.w = q[3];
        locals.def[0] = 0.0f;
        locals.def[1] = 0.0f;
        locals.def[2] = 0.0f;
        r->ReadFloatVector3(locals.out, r->GetTemplateView(locals.view2)->FindFieldById(0x1465), locals.def);
        *(__m128 *)&finalPos = *(__m128 *)locals.out;
        locals.qdef[0] = 0.0f;
        locals.qdef[1] = 0.0f;
        locals.qdef[2] = 0.0f;
        locals.qdef[3] = 1.0f;
        q = (float *)r->ReadFloatVector4ById(locals.out, 0x1466, static_cast<void *>(locals.qdef));
        finalOri.x = q[0];
        finalOri.y = q[1];
        finalOri.z = q[2];
        finalOri.w = q[3];
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1459);
        cameraTarget = r->ReadDword(field, &d);
        b = 255;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1461);
        inventoryMask = r->ReadByte(field, &b);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145b);
        pose = r->ReadDword(field, &d);
        f = 1.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145c);
        poseSpeed = r->ReadFloat(field, &f);
        b = 1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145d);
        poseHumanoid = r->ReadByte(field, &b) != 0;
        f = 0.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1462);
        transitionDelay = r->ReadFloat(field, &f);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1463);
        previousPose = r->ReadDword(field, &d);
        usesPose = pose != -1;
        ECBase::ECString::Format(&poseClip, L"pose_%d", pose);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1469);
        ambientAnimPattern = r->ReadDword(field, &d);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1608);
        crustTarget = r->ReadDword(field, &d);
        d = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1468);
        lod = r->ReadDword(field, &d);
        f = 1.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x146a);
        modelScale = r->ReadFloat(field, &f);

        r->GetListPtrById(locals.list, 0x1456);
        lookAt = 0;
        hasHeadtrackingAction = false;
        headtrackingCacheValid = false;
        realignWanted = false;
        realignSkipsToleranceTest = false;
        realigned = false;
        realignForced = false;
        movedThisStep = false;
        nextRealignTime = 0.0f;
        i = 0;
        unsigned char *__restrict entry = (unsigned char *)(locals.list[0] + 4);
        for (; i < (locals.list[0] ? *(unsigned *)locals.list[0] : 0); ++i, entry += 8)
        {
            unsigned offset = *(volatile unsigned *)(entry + 4);
            locals.ref.block = (Gff4::Block *)locals.list[1];
            locals.ref.imageSize = locals.list[2];
            locals.ref.a = offset;
            locals.ref.typeIndex = *(unsigned short *)entry;
            locals.ref.GetStructReader((unsigned *)&action);
            if (action.dataPtr)
                AddAction(&action);
        }
    }
}

// FUNCTION: 0x007DEAC0
void *EC::Cutscene::Actor::AddAction(void *reader)
{
    Action *action = CreateAction(static_cast<Gff4::StructReader *>(reader));
    if (action != 0)
    {
        actions.push_back(action);
    }
    return action;
}

// FUNCTION: 0x007DDAA0
EC::Cutscene::Actor::Action *EC::Cutscene::Actor::CreateAction(Gff4::StructReader *reader)
{
    int view[4];
    unsigned char def = 0;
    Action *action = 0;
    void *field = reader->GetTemplateView(view)->FindFieldById(0x14b4);
    unsigned char type = reader->ReadByte(field, &def);
    switch (type)
    {
    case 31:
        action = new ActionSound(reader, this);
        break;
    case 11:
        action = new ActionMakeActiveCamera(reader, this);
        break;
    case 17:
        action = new ActionMoveSpline(reader, this);
        break;
    case 18:
        action = new ActionRotate(reader, this);
        break;
    case 20:
        action = new ActionShake(reader, this);
        break;
    case 28:
        action = new ActionHeadtracking(reader, this);
        break;
    case 13:
        action = new ActionCameraFOV(reader, this);
        break;
    case 33:
        action = new ActionLightRadius(reader, this);
        break;
    case 34:
        action = new ActionLightIntensity(reader, this);
        break;
    case 35:
        action = new ActionLightColor(reader, this);
        break;
    case 4:
        action = new ActionPlayAnimation(reader, this);
        break;
    case 27:
        action = new ActionLinkToActor(reader, this);
        break;
    case 32:
        action = new ActionChangeVisibility(reader, this);
        break;
    case 19:
        action = new ActionFrameBufferEffect(reader, this);
        break;
    case 23:
        action = new ActionSpeakLine(reader, this);
        break;
    case 24:
        action = new ActionJumpToCamera(reader, this);
        break;
    case 25:
        action = new ActionJumpToPlace(reader, this);
        break;
    case 36:
        action = new ActionTogglePhysics(reader, this);
        break;
    case 38:
        action = new ActionSnapToWalkmesh(reader, this);
        break;
    case 39:
        action = new ActionOrientationFollowsCurve(reader, this);
        break;
    case 41:
        action = new ActionDrawWeapon(reader, this);
        break;
    case 42:
        action = new ActionPlayMovie(reader, this);
        break;
    case 43:
        action = new ActionAutoAdjustHeight(reader, this);
        break;
    case 44:
        action = new ActionAnimateFace(reader, this);
        break;
    case 45:
        action = new ActionSetGore(reader, this);
        break;
    case 46:
        action = new ActionSetFog(reader, this);
        break;
    case 47:
        action = new ActionSkipMarker(reader, this);
        break;
    }
    return action;
}

// From
// src/Conversation/0x007DD1B0_EC_Cutscene_Actor_ActionAnimateFace_ActionAnimateFace.cpp
// FUNCTION: 0x007DD1B0
EC::Cutscene::Actor::ActionAnimateFace::ActionAnimateFace(Gff4::StructReader *gffStruct, EC::Cutscene::Actor *actor)
    : Action(gffStruct, actor)
{

    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    reader->GetLocalisedString(0x16, LocString()).CopyTo(&loc68);
    {
        unsigned long id = loc68.stringId;
        wsB = ECBase::ECString(id, 0) + L"_m";
    }
    field_0x60 = 0;
    field_0x64 = 0;
    int view;
    void *field = reader->GetTemplateView().FindFieldById(0x15bc);
    if (field != 0)
    {
        *(unsigned char *)&actor = 0;
        field = reader->GetTemplateView().FindFieldById(0x15bc);
        unsigned char b = reader->ReadByte(field, (unsigned char *)&actor);
        field_0x64 = b;
    }
    wsA = wsB;
    if (wsA.size() != 0 && wsB.size() != 0)
    {
        FacialAnimation::FacialAnimationManager *m = FacialAnimation::FacialAnimationManager::Get();
        m->LoadAnimSet(&wsA);
    }
    stop = 1e+10f;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionAnimateFace::vf18()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::Cutscene::Actor::ActionAnimateFace::Reset()
{
}

// FUNCTION: 0x007DD4C0
void CutscenePlayer::Step(float dt, bool playAll)
{
    unsigned int i;

    for (i = 0; i < actors.size(); ++i)
    {
        actors[i]->movedThisStep = false;
        EC::Cutscene::Actor **pa = &actors[i];
        EC::Cutscene::Actor **pd = &actors[i];
        (*pd)->stepStartPosition.v = (*pa)->GetPosition().v;
    }

    ECBase::ECDynArray<float> times((unsigned int)0);
    CollectStepTimes(dt, times);
    float prev = clock - dt;
    std::vector<float>::iterator it = times.begin();
    while (it != times.end())
    {
        for (i = 0; i < actors.size(); ++i)
        {
            actors[i]->Advance(*it - prev, *it, playAll);
        }
        prev = *it;
        ++it;
    }

    if (cameraActor != 0)
    {
        float fov = cameraActor->fov;
        {
            Math::Vector4f orient;
            SetView(const_cast<Math::Vector4f *>(&static_cast<const Math::Vector4f &>(cameraActor->GetPosition())),
                    cameraActor->GetOrientation(&orient), fov);
        }
        SoundManager::Get()->SetListenerPosition(
            const_cast<float *>(&static_cast<const Math::Vector4f &>(cameraActor->GetPosition()).x), 0);
        {
            Math::Vector4f orient;
            SoundManager::Get()->SetListenerOrientationFromQuat(
                static_cast<float *>(cameraActor->GetOrientation(&orient)));
        }
        if (state == 5)
        {
            SoundManager::Get()->FlushListenerPosition();
            SoundManager::Get()->Update(5, dt);
        }
    }

    i = 0;
    while (i < actors.size())
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a->room == -1)
        {
            a->UpdateRoom();
            ++i;
            continue;
        }
        else
        {
            Math::Vector4f start;
            start.x = a->stepStartPosition.x;
            start.y = a->stepStartPosition.y;
            start.z = a->stepStartPosition.z;
            Math::Vector4f current = actors[i]->GetPosition();
            float dx = start.x - current.x;
            float dy = start.y - current.y;
            float dz = start.z - current.z;
            if (fabs(dx) > 0.001f && fabs(dy) > 0.001f && fabs(dz) > 0.001f)
            {
                a->UpdateRoom();
            }
        }
        ++i;
    }
    UpdateLodPositions(clock);
}

// FUNCTION: 0x007DD8D0
void EC::Cutscene::Actor::AddAnimationTree(void *animName)
{
    if (model != 0)
    {
        Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            mgr->GetTree(*static_cast<const ECBase::ECString *>(animName));
        if (tree.target != 0)
        {
            model->AsAnimatable()->AddAnimationTree(tree);
        }
        return;
    }
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                AnimBase *base = creature->GetAnimation();
                base->AddTree(*static_cast<const ECBase::ECString *>(animName), 5);
            }
        }
    }
    else if (assembledEntity != 0)
    {
        assembledEntity->AddTree(*static_cast<const ECBase::ECString *>(animName), 5);
    }
}

// FUNCTION: 0x007DDA00
void EC::Cutscene::Actor::AddOverlayTree()
{
    ECBase::ECString name;
    if (g_rules->GetString(2, appearanceType, 0x4375dac6, &name))
        AddAnimationTree(&name);
}

// FUNCTION: 0x007DF120
void CutscenePlayer::ApplyHenchmanActions()
{
    if (henchmanActor)
    {
        for (int i = henchmanActor->actions.size() - 1; i > 0; --i)
        {
            if (henchmanActor->actions[i]->type == 4)
                ((ECBase::ECDynArray<unsigned int> *)&henchmanActor->actions)->RemoveAt(i);
        }
        for (unsigned int i = 0; i < henchmanActions.Count(); ++i)
        {
            struct
            {
                Gff4::Block *block;
                unsigned int offset;
                unsigned int a, b;
            } image = {henchmanActions.block, henchmanActions.imageSize, 0, 0};
            _WriteBarrier();
            unsigned int value = henchmanActions.list[i * 2 + 2];
            Gff4::GenericRef ref;
            ref.block = image.block;
            ref.typeIndex = *(const unsigned short *)&henchmanActions.list[i * 2 + 1];
            ref.imageSize = image.offset;
            ref.a = value;
            unsigned int reader[4];
            ref.GetStructReader(reader);
            if (reader[3])
                henchmanActor->AddAction(reader);
        }
        for (unsigned int j = 0; j < actors.size(); ++j)
        {
            EC::Cutscene::Actor *a = actors[j];
            for (int k = a->actions.size() - 1; k >= 0; --k)
            {
                EC::Cutscene::Actor::Action *local = a->actions[k];
                if (local->type == 0x1c && static_cast<EC::Cutscene::Actor::ActionHeadtracking *>(local)->field_0x28 ==
                                               static_cast<int>(0xee6b2800))
                {
                    if (a == henchmanActor)
                    {
                        EC::Cutscene::Actor::Action *removed = local;
                        a->actions.RemoveValue(removed);
                    }
                    else
                    {
                        static_cast<EC::Cutscene::Actor::ActionHeadtracking *>(local)->field_0x28 =
                            henchmanActor->actorId;
                    }
                }
            }
        }
    }
}

static __forceinline void InitStageCamera(EC::Cutscene::Actor::ActionJumpToCamera *self)
{
    EC::Cutscene::Actor *owner = self->actor;
    CutscenePlayer *player = owner->player;
    _ReadBarrier();
    const Gff4::ImageHeader *header = static_cast<const Gff4::ImageHeader *>(player->stageData);
    if (!header || player->stageSize <= sizeof(Gff4::ImageHeader) || header->words[0] != 0x20464647)
        return;
    if (self->firstFrame)
    {
        if (header->words[1] != 0x302e3456)
            return;
    }
    else if (header->words[1] != 0x302e3456)
    {
        return;
    }

    // flag45 = isHenchmanStageCamera, flag44 = isDefaultStageCamera
    if (self->flag45)
    {
        EC::Cutscene::Actor *henchman = player->henchmanActor;
        if (henchman)
        {
            ECBase::ECDynArray<EC::Cutscene::Actor::Action *> &actions = henchman->actions;
            for (unsigned index = 0; index < actions.size(); ++index)
            {
                if (actions[index]->type == 0x19)
                {
                    EC::Cutscene::Actor::Action *action =
                        *static_cast<EC::Cutscene::Actor::Action **>(actions.At(index));
                    const ECBase::ECString &place =
                        static_cast<EC::Cutscene::Actor::ActionJumpToPlace *>(action)->field_0x28;
                    self->name = PLAYER_STAGE(self->actor->player)->GetPlaceDefaultCamera(place);
                    break;
                }
            }
        }
        else
        {
            self->name.Assign(L"");
        }
    }
    else if (self->flag44)
    {
        self->name = PLAYER_STAGE(owner->player)->GetPlaceDefaultCamera(self->name);
    }
    self->PlaceStageCamera();
}

// FUNCTION: 0x007DF2F0
void EC::Cutscene::Actor::ActionJumpToCamera::Update(float dt, float tLocal)
{
    if (!flag46)
    {
        InitStageCamera(this);
        flag46 = true;
    }

    actor->SetModelPlace(&position, true);
    actor->SetOrientation(orientation, true);
    actor->fov = fov;
}

// FUNCTION: 0x007DEAF0
void EC::Cutscene::Actor::ActionJumpToCamera::PlaceStageCamera()
{
    ECBase::ECString firstTag;
    ECBase::ECString secondTag;
    ECBase::ECDynArray<ECBase::ECString> lookTargets(0);
    unsigned int lookType = 0;

    if (PLAYER_STAGE(actor->player)
            ->GetCameraPose(name, position, orientation, fov, firstTag, secondTag, lookTargets, lookType))
    {
        CutscenePlayer *player = actor->player;
        const Math::Vector4f &translation = player->stagePosition;
        {
            Math::Vector4f rotated;
            Math::Vector4f *result = Quaternion::RotateVector(&rotated, &player->stageOrientation,
                                                              reinterpret_cast<const Vector3 *>(&position));
            position.v = _mm_add_ps(translation.v, result->v);
        }
        _ReadWriteBarrier();
        {
            Quaternion result;
            orientation = *Quaternion::Multiply(&result, actor->player->stageOrientation, orientation);
        }
        if (lookType == 2)
            ApplyLookAtPitch(firstTag, secondTag, lookTargets);
        else if (lookType == 1 || lookType == 3)
            ApplyLookAtHeight(secondTag, lookTargets, reinterpret_cast<int *>(&lookType));
    }
}

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString &primaryPlace,
                                                                ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces,
                                                                int *lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor *primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0)
    {
        total = (float)((double)this->GetGroundDelta(&primaryPlace) + 0.0);
        if (*lookingAtType == 1)
        {
            total = (float)((double)primaryActor->GetHeight() - 1.75 + total);
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i)
    {
        ActionJumpToCamera *action = this;
        Actor *found = action->actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], action->start);
        if (found != 0)
        {
            total = action->GetGroundDelta(&secondaryPlaces[i]) + total;
            if (*lookingAtType == 1)
            {
                total = (float)((double)found->GetHeight() - 1.75 + total);
            }
            count = count + 1;
        }
    }
    float avg = total;
    if (count > 0)
    {
        avg = total / (float)(unsigned int)count;
    }
    __m128 current = *(__m128 *)&position;
    __declspec(align(16)) Math::Vector4f delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    *(__m128 *)&position = _mm_add_ps(current, *(__m128 *)&delta);
}

// FUNCTION: 0x007DE220
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtPitch(ECBase::ECString &placeA, ECBase::ECString &placeB,
                                                               ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces)
{
    Actor *target = actor->player->FindActorJumpedToPlaceAt(placeB, start);
    Actor *source = actor->player->FindActorJumpedToPlaceAt(placeA, start);
    if (target && source)
    {
        float sourceHeight = source->GetHeight();
        float targetHeight = target->GetHeight();
        float sourceGround = GetGroundDelta(&placeA);
        float targetGround = GetGroundDelta(&placeB);

        Math::Vector4f sourceWorld;
        __m128 targetWorld;
        struct
        {
            Quaternion temp;
            __declspec(align(16)) Vector3 targetPlace;
            float targetPlaceW;
            Quaternion pitch;
            __declspec(align(16)) Vector3 sourcePlace;
        } work;
        actor->GetStagePlacePosition(&work.targetPlace, &placeB);
        actor->GetStagePlacePosition(&work.sourcePlace, &placeA);

        CutscenePlayer *p = actor->player;
        {
            Math::Vector4f sum;
            F32vec4 rotated(Quaternion::RotateVector(&Math::Vector4f(), &p->stageOrientation, &work.targetPlace)->v);
            __m128 offset = p->stagePosition.v;
            _ReadBarrier();
            p = actor->player;
            _mm_store_ps(&sum.x, _mm_add_ps(rotated, offset));
            targetWorld = sum.v;
        }
        sourceWorld.v = _mm_add_ps(p->stagePosition.v,
                                   Quaternion::RotateVector(&sourceWorld, &p->stageOrientation, &work.sourcePlace)->v);

        float dz = position.z - sourceWorld.z;
        {
            __declspec(align(16)) Vector3 toTarget;
            _mm_store_ps(&toTarget.x, _mm_sub_ps(targetWorld, _mm_load_ps(&position.x)));
            // flag44 = isDefaultStageCamera, flag45 = isHenchmanStageCamera; in the original exe both
            // branches of each `if` compute the same expression.
            float ratio;
            if (flag45)
                ratio = static_cast<float>(sourceHeight / 1.75);
            else
                ratio = static_cast<float>(sourceHeight / 1.75);
            float product = dz * ratio;
            float diff = product - dz;
            if (flag44)
                dz = diff + sourceGround;
            else
                dz = diff + sourceGround;
            Vector3::ProjectOnto(reinterpret_cast<Vector3 *>(&sourceWorld), &toTarget,
                                 orientation.GetYAxis(reinterpret_cast<Vector3 *>(&work.temp)));
        }
        double delta = static_cast<float>(targetHeight - 1.75 + targetGround) - static_cast<double>(dz);
        float zero = 0;
        float sum = sourceWorld.x * sourceWorld.x + sourceWorld.y * sourceWorld.y + zero * zero;
        float distance = sqrtf(sum);
        double angle = atan(static_cast<double>(static_cast<float>(delta / distance)));
        work.pitch.FromAxisAngle(&orientation.GetXAxis(reinterpret_cast<Vector3 *>(&work.temp))->x, angle);
        position.z += dz;
        orientation = *Quaternion::Multiply(&work.temp, work.pitch, orientation);
    }
}

// FUNCTION: 0x007DE460 EC::Cutscene::ActorMember168Core::ActorMember168Core
void EmitActorMember168CoreConstructor(EC::Cutscene::ActorMember168Core *value,
                                       const EC::Cutscene::ActorMember168Core::Compare &compare,
                                       const EC::Cutscene::ActorMember168Core::EntryList::allocator_type &allocator)
{
    value->EC::Cutscene::ActorMember168Core::ActorMember168Core(compare, allocator);
}

// From src/Conversation/0x007DE970_EC_Cutscene_Actor_SetModel.cpp
// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject *newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0)
    {
        CCCreature *mc = GetMappedCreature();
        if (mc != 0)
        {
            mc->ResetVisualState();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned)
    {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree);
    ECBase::ECDynArray<GraphicsStructures::ILight *> *lv =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (lv != 0)
    {
        unsigned i;
        unsigned count = lv->size();
        i = 0;
        if (i < count)
            do
            {
                (*lv)[i]->MarkPriority();
                ++i;
            } while (i < count);
    }
}

// FUNCTION: 0x007DECB0 EC::Cutscene::ActorMember168Core::~ActorMember168Core
void EmitActorMember168CoreDestructor(EC::Cutscene::ActorMember168Core *value)
{
    value->EC::Cutscene::ActorMember168Core::~ActorMember168Core();
}

static __forceinline void CopyPosition(CutscenePlayer::BindRecord::Float3 &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

template __declspec(noinline) void std::vector<CutscenePlayer::BindRecord>::push_back(
    const CutscenePlayer::BindRecord &);

extern LodManager g_lodManager;

extern unsigned char g_areaChunkQueueEmpty;

// the area's chunk manager, read through an inline accessor (Update reloads the
// area for the second store)
static __forceinline EC::ChunkManager *AreaChunkManager(CCArea *area)
{
    return area->chunkManager_658;
}

// FUNCTION: 0x007DF4A0
EC::Cutscene::ActorMember168::ActorMember168(Multithreading::SynchSafePointer<int> value)
    : ActorMember168Core(Compare(), EntryList::allocator_type()), ptr(value)
{
}

// FUNCTION: 0x007DF530
EC::Cutscene::ActorMember168::~ActorMember168()
{
}

// FUNCTION: 0x007E04E0
EC::Cutscene::Actor::~Actor()
{
    ECBase::ECDynArray<unsigned int> crust(crustActorIds);
    for (unsigned int i = 0; i < crust.size(); ++i)
    {
        DetachCrust(GetActorIdOf(this), CrustAt(crust, i));
    }
    if (crustApplied != 0 && crustTarget != -1)
    {
        DetachCrust(crustTarget, GetActorIdOf(this));
    }
    if (usesPose != false)
    {
        RemoveAnimation(&treeName, &poseClip);
    }
    actions.DeleteAllVirtual(0);
    LookAt *p = lookAt;
    if (p != 0)
    {
        delete p;
        lookAt = 0;
    }
    if (model != 0 && modelNotOwned == false)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        CCCreature *piVar4 = GetMappedCreature();
        if (piVar4 != 0)
        {
            if (modelNotOwned == false)
            {
                piVar4->ResetVisualState();
                delete piVar4;
                piVar4 = 0;
            }
            else
            {
                piVar4->GetAnimation()->RemoveTree(&player->blendtree, 5);
            }
            if (appearanceType == 1000)
            {
                AnimBase *animation = piVar4->GetAnimation();
                animation->weightRequests.SetRequest(1, 1, 0.0f, -1.0f);
            }
        }
    }
    void *ent = GetEntity();
    if (ent != 0 && modelNotOwned == false && assembledEntity != 0)
    {
        assembledEntity->RemoveFromScene();
        assembledEntity->Unload();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    if (player->cameraActor == this)
    {
        player->cameraActor = 0;
    }
    CutscenePlayer::BindRecord *br = bindRecord;
    if (br != 0)
    {
        delete br;
        bindRecord = 0;
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EC::Cutscene::Actor::ActionSound::vf18()
{
    return 1;
}

// the exe folds these trivial Action virtuals with Stub::NoOp / NoOp_4 / NoOp_8 / ReturnFalse
void EC::Cutscene::Actor::Action::Update(float, float)
{
}

void EC::Cutscene::Actor::Action::Reset()
{
}

void EC::Cutscene::Actor::Action::Stop()
{
}

void EC::Cutscene::Actor::Action::SetPaused(bool)
{
}

void EC::Cutscene::Actor::Action::CollectDependencies(void *)
{
}

bool EC::Cutscene::Actor::Action::vf18()
{
    return false;
}

bool EC::Cutscene::Actor::Action::WantsSubsteps()
{
    return false;
}

void EC::Cutscene::Actor::Action::OnBind()
{
}

// FUNCTION: 0x007E0DD0
template <> FollowerMap::WStringMap(FollowerEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x007E0E90
template <> FollowerMap::~WStringMap()
{
}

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

// FUNCTION: 0x007E26E0
CutscenePlayer::CutscenePlayer(const ECBase::ECString &resourceName)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation(InitializePosition(viewPosition), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation(InitializePosition(stagePosition), 0, 0, 1), stageResource(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((unsigned int)InitializePosition(conversationTurnOffset)), soundProjects(), jumpTarget(0.0f),
      skipped(false), preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri(InitializePosition(lodOriginPos), 0, 0, 1), henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    name = resourceName;
    cutsceneResource = Resources::Find(resourceName, DAT_00AF046C);
    if (!cutsceneResource.resource)
    {
        *(volatile int *)&state = 6;
        return;
    }
    unsigned int size = cutsceneResource.Size();
    unsigned int *data = (unsigned int *)cutsceneResource.Data();
    GffImageSpan image;
    image.data = data;
    image.size = size;
    if (!ValidImage(image))
    {
        state = 6;
        return;
    }
    int reader[4];
    ((Gff4::ImageView *)&image)->GetRootStructReader(reader);
    Load((Gff4::StructReader *)reader, true);
}

class Resource;

__forceinline void ZeroPosition(Math::Vector4f &v)
{
    v.x = 0;
    v.y = 0;
    v.z = 0;
}

// FUNCTION: 0x007E2A70
CutscenePlayer::CutscenePlayer(Gff4::StructReader *gff4Struct, const ECBase::ECString &name)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation((ZeroPosition(viewPosition), 0), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation((ZeroPosition(stagePosition), 0), 0, 0, 1), stageResource(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((ZeroPosition(conversationTurnOffset), 0)), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(), lodOriginOri((ZeroPosition(lodOriginPos), 0), 0, 0, 1),
      henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    this->name = name;
    Load(gff4Struct, true);
}

// The line getters use the embedded GFF image as their receiver.

typedef Core::ListQueue<unsigned int> ActorDependencyList;

typedef Map<unsigned int, ActorDependencyList> ActorDependencyMap;

typedef ActorDependencyMap::Tree::_Mybase ActorDependencyTree;

template __declspec(noinline) ActorDependencyList &ActorDependencyList::operator=(const ActorDependencyList &);

template __declspec(noinline) ActorDependencyMap::Map(ActorDependencyList);

template __declspec(noinline) ActorDependencyList &ActorDependencyMap::Tree::operator[](const unsigned int &key);

template __declspec(noinline) ActorDependencyTree::iterator ActorDependencyTree::erase(ActorDependencyTree::iterator);

static __forceinline ActorDependencyList &ActorDependencies(ActorDependencyMap &dependencies,
                                                            ActorDependencyMap::Iterator it)
{
    return it.valid ? it.it->second : dependencies.defaultValue;
}

// FUNCTION: 0x007E2D70
void CutscenePlayer::SortActors()
{
    unsigned int output;
    ActorDependencyMap dependencies((ActorDependencyList(0)));
    unsigned int i;
    for (i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *actor = actors[i];
        unsigned int key = reinterpret_cast<unsigned int>(actor);
        actor->CollectDependencies(&dependencies.entries[key]);
    }

    output = 0;
    while (!dependencies.entries.empty())
    {
        ActorDependencyMap::Iterator it = dependencies.Begin();
        unsigned int selected;
        unsigned int key;
        for (;;)
        {
            if (ActorDependencies(dependencies, it).empty())
            {
                selected = dependencies.Key(it);
                key = selected;
                break;
            }
            dependencies.Next(it);
            if (!it.valid)
                goto fallback;
        }
        if (!selected)
        {
        fallback:
            if (dependencies.entries.empty())
                it.valid = false;
            else
            {
                it.it = dependencies.entries.begin();
                it.valid = true;
            }
            selected = dependencies.Key(it);
            key = selected;
        }
        actors[output++] = reinterpret_cast<EC::Cutscene::Actor *>(selected);
        if (it.valid)
            dependencies.entries.erase(it.it);
        for (dependencies.Begin(it); it.valid; dependencies.Next(it))
            ActorDependencies(dependencies, it).ListRemoveValue(&key);
    }

    for (i = 0; i < actors.size(); ++i)
        if (actors[i]->master)
        {
            EC::Cutscene::Actor *actor = actors[i];
            actors.RemoveAt(i);
            actors.InsertAt(actor, 0);
            break;
        }
}

// FUNCTION: 0x007E30B0
bool CutscenePlayer::BindObjectToActor(volatile int actorId, CCObject *object, bool putBack)
{
    CutscenePlayer *self = this;
    if (object != 0)
    {
        object->ResetFade();
    }
    EC::Cutscene::Actor *actor = self->FindActorById(actorId);
    if (actor != 0)
    {
        CCObject *obj = object;
        if (obj)
        {
            obj->notHeldByCutscene = 0;
            CCCreature *iVar4 = obj->GetCreature();
            CCPlaceable *placeable = obj->AsPlaceable();
            if (iVar4 == 0 && placeable == 0)
                goto null_object;
            actor->bindRecord = new BindRecord();
            if (actor->bindRecord != 0)
            {
                if (iVar4 != 0)
                {
                    actor->SetMappedObject(iVar4->CGameObject_data.Get());
                    if (henchmanTag.size() != 0 && henchmanActor == 0)
                    {
                        if (iVar4->tagText == henchmanTag)
                        {
                            henchmanActor = actor;
                            ApplyHenchmanActions();
                        }
                    }
                }
                else
                {
                    actor->boundPlaceableId = placeable->CGameObject_data.Get();
                    if (obj->CCObject::GetCurrentModel() != 0)
                    {
                        Graphics::IRenderable *renderable =
                            static_cast<Graphics::IBaseObject *>(obj->CCObject::GetCurrentModel())->AsRenderable();
                        static_cast<GraphicsStructures::Object *>(renderable->GetAnimatable())
                            ->AppendEntryNames(&actor->bindRecord->animationTreeNames);
                        actor->SetModel(static_cast<Graphics::IBaseObject *>(obj->CCObject::GetCurrentModel()), true);
                    }
                }
                actor->bindRecord->objectId = obj->CGameObject_data.Get();
                CopyPosition(actor->bindRecord->position, obj->position);
                CopyPosition(actor->bindRecord->facing, obj->orientation);
                actor->bindRecord->putBack = putBack;
                CopyPosition(actor->bindRecord->finalPos, actor->finalPos);
                actor->bindRecord->finalOri = actor->finalOri;
                bindRecords.push_back(*actor->bindRecord);
                return true;
            }
            return false;
        }
    null_object:
        actor->modelResRef.Assign(L"tools_null");
        return true;
    }
    return false;
}

// FUNCTION: 0x007E3330
bool CutscenePlayer::BindObjectIdToActor(int actorId, int objectId, bool putBack)
{
    if (g_clientExoApp != 0 && objectId != -1)
    {
        CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
        if (obj != 0)
        {
            CCObject *object = obj->AsObject();
            if (object != 0)
            {
                return BindObjectToActor(actorId, object, putBack);
            }
        }
        return false;
    }
    return BindObjectToActor(actorId, 0, false);
}

// FUNCTION: 0x007E3390
bool CutscenePlayer::BindObjectIdToActorByTag(const ECBase::ECString &tag, int objectId, bool putBack)
{
    EC::Cutscene::Actor *actor = FindActorByTag(tag);
    if (actor != 0)
    {
        return BindObjectIdToActor(actor->actorId, objectId, putBack);
    }
    return false;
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
            int id;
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
                    ECBase::ECDynArray<int> *used = &player->usedObjectIds;
                    used->push_back(id);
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
                    union {
                        unsigned int word;
                        unsigned char byte;
                    } slot;
                    unsigned char s = 3;
                    slot.byte = s;
                    do
                    {
                        EquipWeaponModel(slot.word, app, (AnimBaseWield *)assembledEntity, ~0u);
                        ++s;
                        slot.byte = s;
                    } while (s < 5);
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

unsigned char g_areaChunkQueueEmpty = 1;

// FUNCTION: 0x007E3D30
bool CutscenePlayer::Update(float dt)
{
    bool playAll = true;
    unsigned char flag = 0;
    if (EclipseGame::Get())
        flag = EclipseGame::Get()->f259;
    if (!cameraActor && g_clientExoApp)
    {
        void *camera = g_clientExoApp->GetCamera();
        if (camera)
            SoundManager::Get()->SetListenerPosition((float *)((char *)camera + 0x70), 0);
    }
    switch (state)
    {
    case 0:
        if (!AreResourcesLoaded())
            break;
        MoveHenchmanActorsToEnd();
        MoveCrustActorsToEnd();
        state = 1;
    case 1: {
        if (area && area->chunkManager_658)
        {
            area->chunkManager_658->useViewers = false;
            AreaChunkManager(area)->f580 = true;
        }
        for (unsigned int i = 0; i < actors.size(); ++i)
        {
            if (!actors[i]->bindRecord && actors[i]->Bind() && yieldWhileBinding && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->ShowScene(0x21);
                    _ReadWriteBarrier();
                }
                return true;
            }
        }
        UpdateLodPositions(0.0f);
        EC::ChunkManager *chunks = 0;
        if (area && (chunks = area->chunkManager_658) != 0)
            chunks->Update();
        g_lodManager.Update(1000.0f);
        int count = 0;
        for (;;)
        {
            char lodPending = g_lodManager.updatePending;
            bool roomPending = chunks && chunks->CountPendingRooms() != 0;
            if (!lodPending && !roomPending)
                break;
            if (roomPending)
                chunks->Update();
            if (lodPending)
                g_lodManager.Update(1000.0f);
            if ((yieldWhileBinding || count > 10000) && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->ShowScene(0x21);
                    _ReadWriteBarrier();
                }
                return true;
            }
            ++count;
        }
        SortActors();
        state = 2;
    }
    case 2:
        if ((flags & 2) && g_areaChunkQueueEmpty)
        {
            if (area)
                area->SuspendForCutscene(1);
            g_graphics->SetCutsceneRunning();
            if (scene && scene->umbraScene)
                scene->umbraScene->BuildSceneDatabase();
            if (flags & 4)
                state = 5;
            else
            {
                g_clientExoApp->projectileManager->ClearProjectiles();
                for (unsigned int i = 0; i < bindRecords.size(); ++i)
                {
                    CCObject *object = g_clientExoApp->GetObjectById(GetBindRecord(i).objectId);
                    if (object)
                        object->SetShownInRoom(true);
                }
                for (unsigned int i = 0; i < actors.size(); ++i)
                {
                    if (actors[i]->bindRecord)
                    {
                        actors[i]->Bind();
                        if (!conversation)
                        {
                            unsigned int id = actors[i]->boundPlaceableId;
                            if (id != ~0u)
                            {
                                CCObject *object = g_clientExoApp->GetObjectById(id);
                                if (object)
                                    object->AIUpdate(0.0f);
                            }
                        }
                    }
                }
                if (conversation)
                    conversation->RemoveMarkedParticipants();
                if (cameraActor)
                {
                    Quaternion orientation;
                    SetView(&cameraActor->GetPosition(), cameraActor->GetOrientation(&orientation), cameraActor->fov);
                }
                state = 3;
                if (ownsScene && scene && g_graphics->GetCurrentScene() != scene)
                {
                    savedScene = g_graphics->GetCurrentScene();
                    EclipseGame::Get()->SetCurrentScene(scene);
                }
                if (!animatic.empty() && EclipseGame::Get() && !flag)
                {
                    state = 7;
                    static_cast<GameModeMovie *>(g_clientExoApp->GetGameModeController()->modes[10])
                        ->PlayMovie(&(animatic + L".bik"));
                }
            }
        }
        if (scene)
        {
            Renderer::LightManagerDefault *lights = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
            lights->useLightSubsets = lightOcclusion;
            lights->MarkLayoutChanged();
        }
        if (state != 3)
            break;
    case 3:
        if (g_areaChunkQueueEmpty)
        {
            switch (warmUp)
            {
            case 0:
                warmUp = 1;
                dt = 0.0f;
                if (g_clientExoApp)
                    g_clientExoApp->guiSystem->CloseScene(0x21);
                playAll = false;
                break;
            case 1:
                warmUp = 2;
                dt = 0.0f;
            case 2: {
                accumulator += dt;
                if (accumulator < jumpTarget)
                {
                    accumulator = jumpTarget;
                    for (unsigned int i = 0; i < actors.size(); ++i)
                        actors[i]->StopActions();
                    speakingLines = 0;
                    playAll = false;
                }
                jumpTarget = 0.0f;
                int frame = (int)(accumulator * fps + 0.5);
                if (!ended && frame >= lastFrame)
                {
                    frame = lastFrame;
                    ended = true;
                }
                float time = (float)frame / fps;
                dt = time - clock;
                clock = time;
                break;
            }
            }
            Step(dt, playAll);
            if (ended && !holdAtEnd)
                Skip();
        }
        if (area)
            area->UpdateLayout();
        if (state == 7)
        {
            if (g_clientExoApp)
                g_clientExoApp->guiSystem->CloseScene(0x21);
            return false;
        }
        break;
    case 5: {
        accumulator = dt;
        float oldTime = clock;
        clock = (float)(int)(accumulator * fps + 0.5) / fps;
        if (seekMode || clock < oldTime)
        {
            oldTime = 0.0f;
            for (unsigned int i = 0; i < actors.size(); ++i)
            {
                actors[i]->StopActions();
                actors[i]->Reset();
            }
        }
        Step(clock - oldTime, true);
        break;
    }
    case 6:
    case 7:
        if (g_clientExoApp)
            g_clientExoApp->guiSystem->CloseScene(0x21);
        return false;
    }
    if ((unsigned int)state <= 2 && showLoadingScene && g_clientExoApp)
        g_clientExoApp->guiSystem->ShowScene(0x21);
    return true;
}

// FUNCTION: 0x007D6E40 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray<EC::Cutscene::Actor::ClipRecord>

// FUNCTION: 0x007D7940 ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>

// Folded by /OPT:ICF with std::pair<ECBase::ECString, ECBase::ECString>::pair (0x005B6E30).
EC::Cutscene::Actor::ClipRecord::ClipRecord()
{
}
