#include "NoWinClassMacros.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ScriptVariableTable.h"
#include "StringMap.h"

// Out-of-line STL / ECDynArray specializations matching the exe's call
// boundaries. Must appear before headers that instantiate ECDynArray<unsigned
// int/int/void*> and match ChunkPool.h's vector<void*>/vector<unsigned int>
// destructor declarations.
template <> std::vector<void *>::~vector() throw();
template <> std::vector<unsigned int>::~vector() throw();
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> std::vector<int>::size_type std::vector<int>::size() const;
template <> void std::vector<unsigned char>::push_back(const unsigned char &value);
template <> bool std::vector<void *>::empty() const;
template <> std::vector<unsigned int>::vector(size_type);
template <> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template <> ECBase::ECDynArray<unsigned int *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<unsigned int *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<unsigned int *>::_Tidy();
template <> ECBase::ECDynArray<int>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<int>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<int>::_Tidy();
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}
template <> void std::vector<ECBase::ECString>::_Tidy();
template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();
template <> ECBase::ECDynArray<float>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<float>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<float>::_Tidy();
template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int);

// The creature-pool constructor folds with another StringMap instantiation.
typedef ECBase::ECDynArray<unsigned int> AreaIdList;
typedef StringMap<AreaIdList *, ECBase::ECString> PoolStringMap;
typedef PoolStringMap::Map::_Mybase PoolHash;
typedef PoolHash::_Mylist PoolHashList;
typedef PoolHash::_Myvec PoolHashBuckets;
template <> PoolHashList::_Nodeptr PoolHashList::_Buynode();
template <> PoolHashList::~list();
template __declspec(noinline) void PoolHashBuckets::_Construct_n(size_type, const value_type &);

typedef stdext::_Hmap_traits<ECBase::ECString, AreaIdList *, PoolHash::key_compare, PoolHash::allocator_type, false>
    PoolHashTraits;
// The stock comparator has no state to copy.
template <> __forceinline PoolHashTraits::_Hmap_traits(const key_compare &)
{
}

// FUNCTION: 0x005CADD0 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString, ECBase::ECDynArray<unsigned int> *> >::_Hash
template __declspec(noinline) PoolHash::_Hash(const key_compare &, const allocator_type &);

template <> __forceinline PoolStringMap::StringMap(AreaIdList *value) : defaultValue(value)
{
}

template <> std::vector<ScriptVariable> &std::vector<ScriptVariable>::operator=(const std::vector<ScriptVariable> &);
template <> __declspec(nothrow) void std::vector<ScriptVariable>::_Tidy();

// The script bucket array takes this constructor by address.
// FUNCTION: 0x0068A3C0 ECBase::ECDynArray<ScriptVariable>::ECDynArray
template <>
inline __declspec(noinline) ECBase::ECDynArray<ScriptVariable>::ECDynArray(
    const ECBase::ECDynArray<ScriptVariable> &other)
{
    std::vector<ScriptVariable>::operator=(other);
}

class CCCreature;
template <> std::vector<CCCreature *>::size_type std::vector<CCCreature *>::size() const;

#include "CCArea.h"

template <>
__forceinline DefaultHashMap<ECBase::ECString, AreaIdList *>::DefaultHashMap(AreaIdList *value) : PoolStringMap(value)
{
}

#include "ObjectTimer.h"
#include "SoundManager.h"
#include "OnMinimapScaleChangedMessage.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CGameObject.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "EC/ChunkManager.h"
#include "IRoomLayout.h"
#include "CCModule.h"
#include "LoadVFXTask.h"
#include "CCObject.h"
#include "CCSoundObject.h"
#include "MusicController.h"
#include "CCTrigger.h"
#include "CCTriggerAudioReverb.h"
#include "CCTriggerAudioMusicVolume.h"
#include "EclipseGame.h"
#include "Renderer/FrameBufferEffects.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/Attribute.h"
#include "Math/Vector4f.h"
#include <string.h>
#include <math.h>
#include "ResRef.h"
#include "SEffectsHolder.h"
#include "VisualEffectParams.h"
#include "Stub.h"
#include "CGameEffect.h"
#include "CResARE.h"
#include "CCPlaceable.h"
#include "Store.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "CCAreaOfEffectObject.h"
#include "CRules.h"
#include "CPhysicsTriggerReport.h"
#include "EffectList.h"
#include "MovementPath.h"
#include "Geometry.h"
#include "MovementParameters.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>
#include "CCParty.h"
#include "ExploredAreaMap.h"
#include "PooledList.h"
#include "TexManager/DDSResourceHelper.h"
#include <vector>
#include "Math/Sphere.h"
#include <new>
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Pathfinding/World.h"
#include "World.h"
#include "KDCreatureBranch.h"
#include "KDCreatureNode.h"
#include "RoomMask.h"
#include "CRoom.h"
#include "KDCreatureList.h"
#include "Resources.h"
#include "CVirtualMachine.h"
#include "SpellRimSlots.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "GroupHostility.h"
#include "AIEventList.h"
#include "ClientAIMaster.h"
#include "CProjectileManager.h"
#include "Quaternion.h"
#include "CCTriggerTrap.h"
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioVolume.h"
#include "SaveGame.h"
#include "CreaturePoolRef.h"
#include "EventListener.h"
#include "GameModeController.h"
#include "GameModeLoading.h"
#include "GameModeLoadingState.h"
#include "CameraControllerExplore.h"
#include "CameraRig.h"
#include "CCWayPoint.h"
#include "SmartData/TokenManager.h"
#include "VfxManager.h"
#include "AIMaster.h"
#include <float.h>
#include <algorithm>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"

inline Resources::~Resources()
{
    Release();
}
inline EffectsHolder::~EffectsHolder()
{
}
inline SEffectsHolder::~SEffectsHolder()
{
}
inline Messages::Private::MessageHandler::MessageHandler()
{
}

// The destructor is inline and empty in the exe's callers (out-of-line copy
// 0x0069F740).
inline Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void *src)
{
    if (src)
    {
        *this = src;
    }
    else
    {
        pointX = 0.0f;
        pointY = 0.0f;
        physicsActor = 0;
        pointZ = 0.0f;
        collisionMask = 0;
        normalX = 0.0f;
        ownerSimulatable = 0;
        normalY = 0.0f;
        objectId = -1;
        i2C = 0;
        normalZ = 1.0f;
        const_cast<int &>(volatileWrittenFields) = 0;
        roomId = -1;
        soundMaterial = -1;
        f30 = 0.0f;
    }
}

typedef Math::CollisionOutputParameter GroundHit;
template <> inline __declspec(noinline) std::vector<GroundHit>::size_type std::vector<GroundHit>::size() const
{
    return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
}
template <> ECBase::ECDynArray<GroundHit>::ECDynArray(unsigned int);
template <> std::vector<GroundHit>::~vector();
template <> __forceinline ECBase::ECDynArray<GroundHit>::~ECDynArray()
{
}

extern GroundHit g_collisionOutputParameter;
template <> __forceinline GroundHit &ECBase::ECDynArray<GroundHit>::operator[](unsigned index)
{
    if (index < InlineSize())
        return CheckedAt(index);
    return g_collisionOutputParameter;
}

static __forceinline float AbsoluteValue(float value)
{
    return static_cast<float>(fabs(value));
}

static __forceinline bool HasCollisionBit(const GroundHit &hit, int bit)
{
    unsigned mask = static_cast<unsigned>(hit.collisionMask);
    return (static_cast<unsigned char>(mask >> bit) & 1) != 0;
}

// Remaining out-of-line STL / ECDynArray specializations for CCArea types.
template <> void std::vector<IKDNode *>::push_back(IKDNode *const &value);
template <> Math::CollisionOutputParameter &std::vector<Math::CollisionOutputParameter>::operator[](unsigned);
template <>
CCArea::CreaturePoolMap::Map::size_type CCArea::CreaturePoolMap::Map::_Mybase::count(const ECBase::ECString &key) const;
template <> ECBase::ECDynArray<EventListenerEntry *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<EventListenerEntry *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<EventListenerEntry *>::_Tidy();
template <> inline __declspec(noinline) void std::vector<EventListenerEntry *>::push_back(EventListenerEntry *const &);
template <> ECBase::ECDynArray<KDCreatureNode *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<KDCreatureNode *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<KDCreatureNode *>::_Tidy();
template <> ECBase::ECDynArray<CreatureTreeEntry>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<CreatureTreeEntry>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<CreatureTreeEntry>::_Tidy();
template __declspec(noinline) void std::vector<CreatureTreeEntry>::push_back(const CreatureTreeEntry &value);
template <> ECBase::ECDynArray<IKDNode *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<IKDNode *>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<IKDNode *>::_Tidy();
template <> ECBase::ECDynArray<CGameObject *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<CGameObject *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<CGameObject *>::_Tidy();
template <> ECBase::ECDynArray<CCPlaceable *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<CCPlaceable *>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<CCPlaceable *>::_Tidy();
template <> bool std::vector<CCPlaceable *>::empty() const;
template <> ECBase::ECDynArray<CCArea::StageEntry>::ECDynArray(unsigned int);
template <> std::vector<CCArea::StageEntry>::~vector();
template <> __forceinline ECBase::ECDynArray<CCArea::StageEntry>::~ECDynArray()
{
}
template <> void std::vector<CCArea::StageEntry>::_Tidy();
template __declspec(noinline) void std::vector<CCArea::StageEntry>::push_back(const CCArea::StageEntry &);
template __declspec(noinline) std::vector<PooledVfx>::vector(const std::vector<PooledVfx> &);
template <>
__forceinline ECBase::ECDynArray<PooledVfx>::ECDynArray(const ECBase::ECDynArray<PooledVfx> &other)
    : std::vector<PooledVfx>(other)
{
}

template __declspec(noinline)
std::vector<CCArea::StageEntry> &std::vector<CCArea::StageEntry>::operator=(const std::vector<CCArea::StageEntry> &);

// FUNCTION: 0x0068A480 ECBase::ECDynArray<CCArea::StageEntry>::ECDynArray
template <>
inline __declspec(noinline) ECBase::ECDynArray<CCArea::StageEntry>::ECDynArray(
    const ECBase::ECDynArray<CCArea::StageEntry> &other)
{
    std::vector<CCArea::StageEntry>::operator=(other);
}

template <> ECBase::ECDynArray<PooledVfx>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<PooledVfx>::~ECDynArray()
{
}
template <> __declspec(nothrow) void std::vector<PooledVfx>::_Tidy();
template <>
Map<std::pair<unsigned int, unsigned int>, ECBase::ECDynArray<unsigned int> >::Map(ECBase::ECDynArray<unsigned int>);
template <>
ECBase::ECDynArray<unsigned int> &std::map<std::pair<unsigned int, unsigned int>, ECBase::ECDynArray<unsigned int> >::
operator[](const std::pair<unsigned int, unsigned int> &);

extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0458;
extern CRules *g_rules;
extern Math::CollisionOutputParameter g_collisionOutputParameter;
void __cdecl _invalid_parameter_noinfo();

// Inline helper keeping GetOrDefault inline even when std::vector<unsigned
// int>::size is specialized out-of-line.
template <class T> static __forceinline T *InlineGetOrDefault(ECBase::ECDynArray<T> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.InlineSize())
    {
        return &arr.CheckedAt(n);
    }
    return &ECBase::ECDynArray<T>::s_default;
}

// Slot 1 returns the node kind in the binary; the headers still declare void.
typedef int(__thiscall *NodeKindQuery)(void *);

#pragma pack(push, 1)
struct LocalRes
{
    char a;
    char b;
    char c;
    struct
    {
        int w[16];
        char tail;
    } ref; // Unconstructed ResRef representation.
};
#pragma pack(pop)

struct ScopedVisualEffectParams : VisualEffectParams
{
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ((Stub *)this)->FreeBuffer_0xC();
    }
};

struct StoreAllocation
{
    void *memory;
    __forceinline StoreAllocation() : memory(::operator new(sizeof(Store)))
    {
    }
    __forceinline ~StoreAllocation()
    {
        ::operator delete(memory);
    }
};

__forceinline void *operator new(unsigned int, StoreAllocation &allocation) throw()
{
    return allocation.memory;
}

struct StoreConstruction
{
    StoreAllocation allocation;
    __forceinline StoreConstruction(Store *&store)
    {
        store = new (allocation) Store();
    }
};

static __forceinline Renderer::FrameBufferEffect *FindEffect(Renderer::FrameBufferEffects *effects,
                                                             const ECBase::ECString &name)
{
    return effects->Find(const_cast<ECBase::ECString *>(&name));
}

// pooledVfx's element, or the area's empty element past the end (inline in the
// exe)
static __forceinline unsigned int PooledVfxCount(ECBase::ECDynArray<PooledVfx> &vfx)
{
    return vfx.InlineSize();
}
static __forceinline PooledVfx *PooledVfxAt(ECBase::ECDynArray<PooledVfx> &vfx, unsigned int i)
{
    if (i < vfx.InlineSize())
    {
        _ReadWriteBarrier();
        return vfx.RawFirst() + i;
    }
    return &CCArea::s_emptyPooledVfx;
}

class __declspec(align(16)) SegPoint
{
  public:
    float x, y, z, w;
    __forceinline SegPoint()
    {
    }
    __forceinline SegPoint(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
};

static __forceinline unsigned int GetDword(Gff4::BlockRef *b, unsigned int id, unsigned int def)
{
    return b->GetRawDword(id, &def);
}

static __forceinline CCSoundObject *NewSound(int id)
{
    return new CCSoundObject(id);
}

// SAMEUNIT: GetRawDword 0x0047C8E0's body must be visible here for
// ReadAreaEffectList's stack packing.
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadUint32Checked(blockOffset + field->unk08,
                                        reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

// SAMEUNIT: the folded getter's body (0x00478290) is visible here for
// SetCurrent's stack packing.
inline __declspec(noinline) float Stub::GetFloat_0xC()
{
    return reinterpret_cast<float *>(this)[3];
}

namespace Core
{
struct AreaVectorOps
{
    template <class T> void VectorReserveIfLarger(unsigned int count);
    template <class K, class V> void MapEraseDeleteVector(const K &key);
};
} // namespace Core

static __forceinline void CopyIterator(CCArea::DoorMap::Iterator &to, const CCArea::DoorMap::Iterator &from)
{
    to.it = from.it;
    to.valid = from.valid;
}

// Aligned storage for the raycast's XYZ copy and SIMD output.
namespace RaycastWalk
{
__declspec(align(16)) struct Vector3 : ::Vector3
{
    float w;
    void *CopyXYZ(void *src);
};
} // namespace RaycastWalk
typedef RaycastWalk::Vector3 SegmentVector;

struct Pos3
{
    float x, y, z;
};

struct HitInfo
{
    int pad0;
    unsigned flags; // +4
    Pos3 pos;       // +8
    Pos3 normal;    // +0x14
    int unk20;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
};

__forceinline Math::CollisionOutputParameter *GetHit(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                     unsigned i)
{
    return hits.RawFirst() && i < hits.Count() ? hits.RawFirst() + i : &g_collisionOutputParameter;
}

struct Frame
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> hits;
    SegmentVector vv;
    __forceinline Frame() : hits(0)
    {
    }
};

static __forceinline ECBase::ECDynArray<unsigned int> *NewPool()
{
    return new ECBase::ECDynArray<unsigned int>(0);
}
static __forceinline void InsertPool(CCArea::CreaturePoolMap &pools, const ECBase::ECString &key,
                                     ECBase::ECDynArray<unsigned int> *ids)
{
    pools.Insert(key, ids);
}

static __forceinline void PutPool(CCArea::CreaturePoolMap &pools, const ECBase::ECString &key,
                                  ECBase::ECDynArray<unsigned int> *value)
{
    ECBase::ECDynArray<unsigned int> *pool = value;
    for (unsigned int i = 0; i < pool->size(); ++i)
        (*pool)[i] = 0xffffffffu;
    pools.Insert(key, value);
}

template <class T> __forceinline void RegisterAreaAttribute(CCArea *area, const wchar_t *text, T *attr)
{
    ECBase::ECString name(text);
    unsigned key = Crc32Wide(name.c_str(), name.size());
    area->AddMember(key, attr);
    area->SetMemberName(&name, key);
}

__declspec(align(16)) struct LosVec4
{
    float x, y, z, w;
    __forceinline LosVec4 operator-(const LosVec4 &o) const
    {
        LosVec4 r;
        *(__m128 *)&r.x = _mm_sub_ps(*(__m128 *)&x, *(__m128 *)&o.x);
        return r;
    }
};

class EventListenerEntry
{
  public:
    unsigned int eventId;
    std::vector<int> objects;
};

static __forceinline bool LoadPathfindGrid(CCArea *self, Pathfinding::World *world, Gff4::StructReader &reader,
                                           void *field, const ECBase::ECString &name)
{
    unsigned int nameId = (unsigned int)name.c_str();
    unsigned int a = self->CGameObject_data.Get();
    unsigned int b = self->CGameObject_data.Get();
    int sBuf[4];
    typedef unsigned int *(__thiscall Gff4::StructReader::*ReadStruct)(int *, Gff4::Field *);
    unsigned int *s =
        (reader.*reinterpret_cast<ReadStruct>(static_cast<Gff4::StructReader (Gff4::StructReader::*)(Gff4::Field *)>(
                     &Gff4::StructReader::GetStructField)))(sBuf, (Gff4::Field *)field);
    return world->AddAreaGrid(b, a, *(Pathfinding::AreaGridBounds *)s, nameId);
}

template <class T> static __forceinline T *InlineData(ECBase::ECDynArray<T> &arr)
{
    if (arr.RawFirst() == 0 || arr.InlineSize() == 0)
        return 0;
    T *p = arr.RawFirst();
    if (p > arr.RawLast())
        _invalid_parameter_noinfo();
    if (p >= arr.RawLast())
        _invalid_parameter_noinfo();
    return p;
}

static __forceinline void WaitForTemplateRimStr(const ECBase::ECString &name)
{
    SpellRimSlots::WaitForTemplateRim(const_cast<ECBase::ECString *>(&name));
}

static __forceinline void PushBackInline(std::vector<unsigned int> *vec, unsigned int *v)
{
    ECBase::ECDynArray<unsigned int> *arr = static_cast<ECBase::ECDynArray<unsigned int> *>(vec);
    unsigned int s = arr->InlineSize();
    if (s < (arr->RawFirst() ? (unsigned int)(*reinterpret_cast<unsigned int **>(reinterpret_cast<char *>(vec) + 0xC) -
                                              arr->RawFirst())
                             : 0))
    {
        unsigned int *l = arr->RawLast();
        *l = *v;
        arr->RawLastRef() = l + 1;
    }
    else
    {
        vec->insert(vec->end(), *v);
    }
}

static __forceinline void CopyLocString(LocString &dst, const LocString &src)
{
    dst.resolved = src.resolved;
    dst.stringId = src.stringId;
    dst.text = src.text;
    dst.tlkFlag = src.tlkFlag;
    dst.hasText = src.hasText;
    dst.isLiteral = src.isLiteral;
}

struct ExpansionEntry
{
    LocString name;
    int id;
};

static __forceinline bool Within(float target, double hit)
{
    return target - (double)1e-6f <= hit && hit <= target + (double)1e-6f;
}

static __forceinline void AddFieldInline(Gff4::Template &local, unsigned int id, unsigned int value)
{
    local.AddField(id, Gff4::FieldType(value));
}

namespace SaveSchema
{
unsigned int __cdecl MakeCRE1Template(void *a);
unsigned int __cdecl MakeAOE1Template(void *a);
void *__cdecl MakeWPT1Template(void *a);
unsigned int __cdecl MakeSTO1Template(void *a);
} // namespace SaveSchema

static __forceinline const Math::Vector4f &CreatureNodePosition(const KDCreatureNode *node)
{
    return static_cast<const CCCreature *>(node->creature)->position;
}
struct CompareByX
{
    bool operator()(const KDCreatureNode *a, const KDCreatureNode *b) const
    {
        return CreatureNodePosition(a).x < CreatureNodePosition(b).x;
    }
};
struct CompareByY
{
    bool operator()(const KDCreatureNode *a, const KDCreatureNode *b) const
    {
        return CreatureNodePosition(a).y < CreatureNodePosition(b).y;
    }
};
template <class P> static __forceinline void SortRange(KDCreatureNode **first, KDCreatureNode **last, P pred)
{
    std::_Sort(first, last, last - first, pred);
}
static __forceinline KDCreatureNode **InlineCheckedBegin(ECBase::ECDynArray<KDCreatureNode *> &v)
{
    KDCreatureNode **p = v.RawFirst();
    if (p > v.RawLast())
        _invalid_parameter_noinfo();
    return p;
}
static __forceinline KDCreatureNode **InlineCheckedEnd(ECBase::ECDynArray<KDCreatureNode *> &v)
{
    KDCreatureNode **p = v.RawLast();
    if (v.RawFirst() > p)
        _invalid_parameter_noinfo();
    return p;
}
template <class P> static __forceinline void SortCreatureNodes(ECBase::ECDynArray<KDCreatureNode *> &v, P pred)
{
    SortRange(InlineCheckedBegin(v), InlineCheckedEnd(v), pred);
}

Messages::ClassInfo CCArea::s_classInfo = {-1, 0};
extern const bool DAT_00B59409;

// ============================================================================
// Functions ordered strictly by ascending exe address
// ============================================================================

// FUNCTION: 0x0066E3D0
void *CCArea::GetTeam(int teamId, int teamType)
{
    return GetTeamMapForType(teamType)->FindValue(teamId);
}

// FUNCTION: 0x0067A050
int CCArea::UpdateTimerAndEffects()
{
    objectTimer->Update();
    UpdateEffects();
    return 1;
}

// FUNCTION: 0x0067A080
void CCArea::ApplyReverbPreset(float fadeTime)
{
    SoundManager::Get()->SetReverbPreset(reverbPreset, 0.0f, fadeTime);
}

// FUNCTION: 0x0067A170
bool CCArea::ImportanceFilterMatches(int importance, int areaMinImportance, int mode)
{
    if (importance == 1 || importance == 0)
    {
        if (areaMinImportance == 1 && mode == 0)
        {
            return importance == 0 || importance == 1;
        }
        if (areaMinImportance == 0 && mode == areaMinImportance)
        {
            return importance == 0;
        }
        if (areaMinImportance == 1 && mode == 1)
        {
            return importance == mode;
        }
    }
    return false;
}

// FUNCTION: 0x0067A260
void CCArea::ResetCreatureTreePools()
{
    treeNodesUsed[0] = 0;
    treeNodesUsed[1] = 0;
}

// FUNCTION: 0x0067A370
bool CCArea::HandleMessage(const OnMinimapScaleChangedMessage &msg)
{
    minimapScale = msg.unk4;
    return true;
}

// FUNCTION: 0x0067A5E0
DAO_IMPLEMENT_CLASS_INFO(CCArea, SmartData::SmartObject::StaticClassInfo())

// FUNCTION: 0x0067AA80
int CCArea::ApplyEffectsAfterLoad()
{
    LocalRes local;
    memcpy(&local.ref, (char *)this + 0x80, 0x41);
    ECBase::ECString name(((ResRef *)&local.ref)->ToCString());
    ((SEffectsHolder *)((char *)this + 0xCC))->ApplyAllEffects(0);
    ((CGameObject *)this)->vf64();
    return 1;
}

// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void *effect)
{
    ScopedVisualEffectParams p;
    CGameEffect *obj = (CGameEffect *)effect;
    reinterpret_cast<CGameObject *>((char *)this + 0xCC)->GetVisualParams(obj, &p, (int *)&effect);
    int h = obj->vfxHandle;
    return CreateVisual((int)&p, h, (int)effect, (int)obj->GetVector(0), (int)obj->GetVector(1));
}

// FUNCTION: 0x0067AC00
int CCArea::ReadStoreList(unsigned int *tree, Gff4::BlockRef *structRef)
{
    struct
    {
        Gff4::BlockRef ref;
        Gff4::BlockRef elem;
    } data;
    data.ref.block = 0;
    data.ref.blockOffset = 0;
    data.ref.offset = 0;
    data.elem.block = 0;
    data.elem.blockOffset = 0;
    data.elem.offset = 0;

    union {
        void *storage;
        unsigned int handle;
    } slot;
    Store *s0;
    struct
    {
        Gff4::BlockRef tmp;
        struct
        {
            unsigned int handle;
            char label[16];
        } list;
    } buffers;
    if (structRef->block != 0)
    {
        data.ref = *structRef->GetStructListField(&buffers.tmp, Gff4::FieldId::SavegameAreaStores);
        if (data.ref.block != 0)
        {
            unsigned int count = data.ref.GetListCount();
            unsigned int n;
            (volatile unsigned int &)n = count;
            unsigned int index = 0;
            if (count > 0)
            {
                do
                {
                    data.elem = *(Gff4::BlockRef *)data.ref.GetStructListElement(&buffers.tmp, index);
                    if (data.elem.block != 0)
                    {
                        reinterpret_cast<StoreConstruction *>(&slot.storage)->StoreConstruction::StoreConstruction(s0);
                        if (s0 != 0)
                        {
                            if (s0->LoadFromAreaStruct(0, 0, &data.elem) == 0)
                            {
                                delete s0;
                            }
                            else
                            {
                                s0->SetLocation(this, &s0->position, 0);
                            }
                        }
                    }
                    index++;
                } while (index < (unsigned int)n);
            }
            return 1;
        }
    }

    if (CResGFF::GetList(&buffers.list, tree, "StoreList") != 0)
    {
        unsigned int index = 0;
        for (; index < CResGFF::GetListCount(&buffers.list); ++index)
        {
            if (CResGFF::GetListElement(&slot.handle, &buffers.list.handle, index) != 0 &&
                CResGFF::GetStructType(&slot.handle) == 0xb)
            {
                Store *s2 = new Store();
                if (s2 != 0)
                {
                    if (s2->LoadFromAreaStruct(static_cast<CResGFF *>(this), &slot.handle, &data.elem) == 0)
                    {
                        delete s2;
                    }
                    else
                    {
                        s2->SetLocation(this, &s2->position, 0);
                    }
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x0067AE60
void CCArea::DeleteObjectById(unsigned int id)
{
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        delete object;
    }
}

// FUNCTION: 0x0067AE90
CCObject *CCArea::GetCCObjectById(unsigned int objectId)
{
    g_clientExoApp->objectArray->GetGameObject(objectId, reinterpret_cast<int *>(&objectId));
    if (objectId != 0)
    {
        return reinterpret_cast<CCObject *>(reinterpret_cast<CGameObject *>(objectId)->AsObject());
    }
    return 0;
}

// FUNCTION: 0x0067AED0
void CCArea::GetDebugString(void *outString)
{
#pragma pack(push, 1)
    struct __declspec(align(1)) PodResRef
    {
        int pad[16];
        char last;
    };
#pragma pack(pop)
    ECBase::ECString *text = static_cast<ECBase::ECString *>(outString);
    CGameObject::GetDebugString(text);
    PodResRef r = *reinterpret_cast<const PodResRef *>(&ref68);
    *text = (*text + L" ResRef:") + ECBase::ECString(reinterpret_cast<ResRef *>(&r)->ToCString());
}

// FUNCTION: 0x0067AFD0
void CCArea::ApplyAreaDataGrade(void *param_1)
{
    unsigned int id;
    Renderer::FrameBufferEffects::LoadFile(static_cast<Resources *>(param_1), frameEffects);
    Renderer::FrameBufferEffect *effect = 0;
    if (frameEffects != 0)
    {
        effect = FindEffect(frameEffects, L"da_hsvmatrix");
    }
    id = areaId;
    ECBase::ECString text;
    if (g_rules->GetString(0xe1, id, 0xb3cba486, &text) && !text.empty())
    {
        colorCurveName = text;
    }
    if (effect != 0)
    {
        float v;
        if (g_rules->GetFloat(0xe1, id, 0xc202deda, &v))
        {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Brightness", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x1fc17917, &v))
        {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Contrast", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x8206386e, &v))
        {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Hue", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0xb3856d57, &v))
        {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Saturation", v);
        }
    }
}

// FUNCTION: 0x0067B1B0
void CCArea::SetCurrentFrameEffects(bool active)
{
    if (active)
    {
        g_currentFrameBufferEffects = frameEffects;
        if (colorCurveName.size() == 0)
        {
            Renderer::FrameBufferEffects::ClearAreaColorCurve();
            return;
        }
        Renderer::FrameBufferEffects::SetAreaColorCurve(&colorCurveName);
        return;
    }
    g_currentFrameBufferEffects = 0;
}

// FUNCTION: 0x0067B200
void CCArea::UpdateLayout()
{
    chunkManager_658->Update();
}

// FUNCTION: 0x0067B210
void CCArea::LoadStaticPhysicsFile(void *position)
{
    unsigned int size;
    void *volatile pos = position;
    EC::ChunkManager *cm = *(EC::ChunkManager *volatile *)&chunkManager_658;
    if (cm)
    {
        if (scene != 0)
        {
            Physics::IPhysicsScene *physics = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
            if (physics != 0)
            {
                cm = chunkManager_658;
                ECBase::ECString path = cm->layoutName + L".bin";
                size = 0;
                ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
                if (file.handle != INVALID_HANDLE_VALUE)
                {
                    file.Read(&size, 4, 1);
                    if (size != 0)
                    {
                        void *buf = ::operator new(size);
                        if (buf != 0)
                        {
                            file.Read(buf, 1, size);
                            physics->LoadStaticPhysics(buf, 0);
                            ::operator delete(buf);
                        }
                    }
                }
            }
        }
        chunkManager_658->LoadStatic(*(const Math::Vector4f *)pos);
    }
}

// FUNCTION: 0x0067B390
void CCArea::UnloadRooms()
{
    if (chunkManager_658)
        chunkManager_658->UnloadRooms();
}

// FUNCTION: 0x0067B3A0
int CCArea::RoomAt(void *point)
{
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        return (int)cm->RoomAt(scene, static_cast<const Math::Vector4f *>(point));
    }
    return 0;
}

// FUNCTION: 0x0067B3D0
int CCArea::GetRoomIdAt(void *point)
{
    int room = RoomAt(point);
    if (room != 0)
    {
        return *(int *)(room + 0x14);
    }
    return -1;
}

// FUNCTION: 0x0067B3F0
IRoomLayout *CCArea::GetRoomByIndex(int index)
{
    EC::ChunkManager *cm = chunkManager_658;
    if (index >= 0 && cm != 0)
    {
        if (index < (int)cm->GetRoomCount())
        {
            return cm->GetRoomAtIndex(index);
        }
    }
    return 0;
}

// FUNCTION: 0x0067B430
void *CCArea::GetRoomById(int id)
{
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        void *p = cm->GetLayoutChunk();
        if (p != 0 && static_cast<IRoomLayout *>(cm->GetLayoutChunk())->roomId == id)
            return cm->GetLayoutChunk();
        int index = 0;
        int count = cm->GetRoomCount();
        if (count > 0)
        {
            do
            {
                IRoomLayout *r = cm->GetRoomAtIndex(index);
                if (r != 0 && r->roomId == id)
                    return r;
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < count);
        }
    }
    return 0;
}

// FUNCTION: 0x0067B4B0
unsigned int CCArea::GetRoomCount()
{
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
        return cm->GetRoomCount();
    return 0;
}

// FUNCTION: 0x0067B4D0
bool CCArea::IsChunkedLayout()
{
    if (chunkManager_658 != 0)
    {
        return chunkManager_658->layoutType == 1 ? true : false;
    }
    return false;
}

// FUNCTION: 0x0067B4F0
void CCArea::RemoveCreature(KDCreatureNode *node, void *creature)
{
    unsigned int entry[2];
    int branch = (*(NodeKindQuery **)node)[1](node);
    CCCreature *c = (CCCreature *)creature;
    if (branch)
    {
        do
        {
            float split;
            ((KDCreatureBranch *)node)->GetSplit((int *)&creature, &split);
            if (split >= (creature == 0 ? (double)c->position.x : (double)c->position.y))
                node = (KDCreatureNode *)((KDCreatureBranch *)node)->left;
            else
                node = (KDCreatureNode *)((KDCreatureBranch *)node)->right;
        } while ((*(NodeKindQuery **)node)[1](node));
    }
    node->GetEntry(entry);
    if (entry[0] == (unsigned int)c)
        node->creature = 0;
}

// FUNCTION: 0x0067B860
bool CCArea::IsCurrentAreaRoomLevel()
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0 && area->chunkManager_658 != 0)
    {
        return area->chunkManager_658->layoutType == 2;
    }
    return false;
}

// FUNCTION: 0x0067BFB0
void CCArea::RunEventScript(CScriptEvent *event, void *script)
{
    CScriptEvent *prev = currentEvent;
    currentEvent = event;
    g_pVirtualMachine->RunScript(static_cast<ECBase::ECString *>(script), CGameObject_data.Get(), 1, event->type);
    SpellRimSlots::OnScriptEvent(event);
    delete event;
    currentEvent = prev;
}

// FUNCTION: 0x0067C010
EventListenerEntry *CCArea::FindEventListenerEntry(unsigned int eventId)
{
    for (unsigned int i = 0;; ++i)
    {
        if (!(i < eventListeners.InlineSize()))
            return 0;
        EventListenerEntry *e = *InlineGetOrDefault(eventListeners, i);
        if (e && e->eventId == eventId)
            return e;
    }
}

// FUNCTION: 0x0067C070
int CCArea::CreateVisual(int request, int a, int b, int c, int d)
{
    if (!g_clientExoApp->GetModule())
        return -1;

    ((int *)request)[1] = CGameObject_data.Get();
    return VfxManager::Get()->Place(reinterpret_cast<VisualEffectParams *>(request), a, b,
                                    reinterpret_cast<const Math::Vector4f *>(c),
                                    reinterpret_cast<const Math::Vector4f *>(d), 0);
}

// FUNCTION: 0x0067C0D0
void CCArea::RestoreStateOnObjects()
{
    for (unsigned int i = 0; i < objectIds.InlineSize(); ++i)
    {
        ECBase::ECDynArray<unsigned int> &ids = objectIds;
        g_clientExoApp->GetObjectById(ids[i])->RestoreState();
    }
}

// FUNCTION: 0x0067C130
void CCArea::UnregisterFromWorld()
{
    Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
    if (world != 0)
    {
        unsigned int areaId = CGameObject_data.Get();
        world->RemoveAreaGrid(areaId);
    }
    resources.Release();
}

// FUNCTION: 0x0067C160
void CCArea::SetSoundsAndMusicActive(bool active)
{
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        CCSoundObject *snd = g_clientExoApp->GetSoundObjectById(objectIds[i]);
        if (snd != 0)
            snd->SetActive((unsigned char)active);
    }
    if (SoundManager::Get()->music != 0)
    {
        MusicController *mc = SoundManager::Get()->music;
        if (active)
        {
            mc->SetTheme(musicPreset, false);
            return;
        }
        mc->SetIntensity(0.0f, 0.0f);
    }
}

// FUNCTION: 0x0067C230
unsigned char CCArea::ActivateSoundByTag(const ECBase::ECString &tag, bool active)
{
    bool found = false;
    unsigned count = objectIds.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        CCSoundObject *obj = g_clientExoApp->GetSoundObjectById(objectIds[i]);
        if (obj && obj->tagText == tag)
        {
            obj->SetActive(active);
            found = true;
        }
    }
    return found;
}

// FUNCTION: 0x0067C2E0
unsigned char CCArea::SetMusicVolumeStateByTag(const ECBase::ECString &tag, int state)
{
    bool result = false;
    unsigned int count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        CCTrigger *trig = g_clientExoApp->GetTriggerById(objectIds[i]);
        if (trig != 0 && trig->AsTriggerAudioMusicVolume() != 0 && trig->tagText == tag)
        {
            trig->AsTriggerAudioMusicVolume()->SetEnterState(state);
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x0067C3B0
void CCArea::SetSceneActive(bool active)
{
    if (active)
    {
        EclipseGame::Get()->SetCurrentScene(scene);
    }
    else
    {
        EclipseGame::Get()->SetCurrentScene(0);
    }
    SetCurrentFrameEffects(active);
    sceneActive = active;
}

// FUNCTION: 0x0067C3F0
unsigned char CCArea::LineOfSight(void *from, void *to, Math::Vector4f *out, int ignoreId, int flags)
{
    int result = 0;
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
        if (ps != 0)
        {
            Math::CollisionOutputParameter co;
            if (ps->RaycastClosestSegment((Physics::RaycastResult *)&co, (const float *)from, (const float *)to, flags,
                                          0))
            {
                bool ok = true;
                if (co.collisionMask & 4)
                {
                    if (co.objectId == ignoreId)
                    {
                        ok = false;
                    }
                    else
                    {
                        CCPlaceable *p = g_clientExoApp->GetPlaceableById(co.objectId);
                        if (p != 0 && !(unsigned char)p->BlocksSight())
                            ok = false;
                    }
                }
                if (ok)
                {
                    result = 3;
                    if (out != 0)
                    {
                        Math::Vector4f tmp;
                        Vector3 src;
                        src.x = co.point.x;
                        src.y = co.point.y;
                        src.z = co.point.z;
                        reinterpret_cast<Vector3 *>(&tmp)->CopyXYZ(&src);
                        out->v = tmp.v;
                    }
                }
            }
        }
    }
    return result == 0;
}

// FUNCTION: 0x0067C530
bool CCArea::IsSegmentClear(void *from, void *to)
{
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
        if (ps != 0)
        {
            Math::CollisionOutputParameter out(0);
            if (!ps->RaycastClosestSegment((Physics::RaycastResult *)&out, (const float *)from, (const float *)to, 0x24,
                                           false))
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0067C610
bool CCArea::LineOfSightRaised(float *from, float *to, int mask, float fromRaise, float toRaise, unsigned int flags)
{
    LosVec4 out;
    volatile LosVec4 b;
    volatile LosVec4 a;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    a.x = from[0];
    a.y = from[1];
    a.z = from[2];
    a.z += fromRaise;
    b.x = to[0];
    b.y = to[1];
    b.z = to[2];
    b.z += toRaise;
    bool hit;
    *reinterpret_cast<unsigned char *>(&hit) = LineOfSight((void *)&a, (void *)&b, (Math::Vector4f *)&out, mask, flags);
    out = out - *(LosVec4 *)to;
    float d = out.x * out.x + out.y * out.y + out.z * out.z;
    float dist = (float)sqrt((double)d);
    bool r = hit | ((double)dist < 0.10000000149011612);
    return r;
}

// FUNCTION: 0x0067C950
float CCArea::GetGridClearance(int unused)
{
    int areaId;
    areaId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                    SmartData::ObserverNotification> *)((char *)this + 4))
                 ->Get();
    Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
    return world->GetClearance(&areaId);
}

// FUNCTION: 0x0067C980
void CCArea::SuspendForCutscene(int emit)
{
    if (chunkManager_658 != 0)
    {
        EC::ChunkManager *layout = chunkManager_658;
        int roomIndex = 0;
        int roomCount = layout->GetRoomCount();
        if (roomCount > 0)
        {
            do
            {
                IRoomLayout *room = layout->GetRoomAtIndex(roomIndex);
                if (room != 0)
                {
                    room->SetSeen(1, 1);
                    room->Show(true);
                    room->SetFadeEnabled(false);
                    room->UpdateDarkness(0.0f);
                }
                ++roomIndex;
                roomCount = layout->GetRoomCount();
            } while (roomIndex < roomCount);
        }
        roomsSeenDirty = 1;
    }
    updateActive = 0;

    unsigned int objectCount = objectIds.InlineSize();
    unsigned int index = 0;
    if (index < objectCount)
    {
        do
        {
            CCObject *object = g_clientExoApp->GetObjectById(objectIds[index]);
            if (object != 0)
            {
                if (g_clientExoApp->GetParty()->IsInParty(objectIds[index]))
                {
                    object->SetShownInRoom(0);
                    object->notHeldByCutscene = 0;
                }
                else
                {
                    object->SetShownInRoom((unsigned char)emit);
                }
            }
            ++index;
        } while (index < objectCount);
    }
}

// FUNCTION: 0x0067CAD0
void CCArea::ResumeAfterCutscene()
{
    unsigned int count;
    updateActive = 1;
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        int index = 0;
        unsigned int n = cm->GetRoomCount();
        if ((int)n > 0)
        {
            do
            {
                IRoomLayout *room = cm->GetRoomAtIndex(index);
                if (room != 0)
                {
                    room->SetFadeEnabled(true);
                }
                index = index + 1;
                n = cm->GetRoomCount();
            } while (index < (int)n);
        }
    }
    count = objectIds.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned int &id = objectIds[i];
        CClientExoApp *app = g_clientExoApp;
        CCObject *obj = app->GetObjectById(id);
        if (obj != 0)
        {
            obj->SetShownInRoom(1);
            obj->notHeldByCutscene = 1;
        }
    }
}

// FUNCTION: 0x0067CBA0
void CCArea::DeleteListedObjects()
{
    while (staticObjectIds.InlineSize() != 0)
    {
        DeleteObjectById(*InlineGetOrDefault(staticObjectIds, 0));
    }
}

// FUNCTION: 0x0067CC00
int CCArea::GetFirstObjectId(unsigned int *outId)
{
    objectCursor = 0;
    if (objectIds.InlineSize() == 0)
    {
        return 0;
    }
    *outId = *InlineGetOrDefault(objectIds, 0);
    return 1;
}

// FUNCTION: 0x0067CC80
int CCArea::GetNextObjectId(unsigned int *outId)
{
    ++objectCursor;
    if (objectCursor < (int)objectIds.InlineSize())
    {
        *outId = objectIds[objectCursor];
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0067CD00
int CCArea::FindObjectIndexByX(unsigned int *outIndex, float x)
{
    int last = objectIds.InlineSize() - 1;
    int hi = last;
    int lo = 0;
    for (;;)
    {
        if (lo >= hi && lo != last)
        {
            if (lo == hi)
            {
                *outIndex = lo;
                return 1;
            }
            return 0;
        }
        int mid = (lo + hi) >> 1;
        CCObject *obj = GetCCObjectById(objectIds[mid]);
        if (obj == 0)
            break;
        if (obj->position.x >= x)
        {
            if (mid == hi)
            {
                *outIndex = mid;
                return 1;
            }
            hi = mid;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0067CDD0
void *CCArea::FindNearestNamedEntry(void *name, float *position)
{
    static char s_noEntry[0x50];
    float bestDist = FLT_MAX;
    int bestIdx = -1;
    unsigned i = 0;
    void *nm = name;
    float *pos = position;
    float sq = 0.0f;
    unsigned off = 0;
    for (;;)
    {
        if (!(i < stages.InlineSize()))
            break;
        char *src = (char *)InlineGetOrDefault(stages, i);
        ECBase::ECString *s = (ECBase::ECString *)(src + 0x18);
        if (*s == *(const ECBase::ECString *)nm)
        {
            SegmentVector v;
            v.CopyXYZ(src);
            SegmentVector d;
            _mm_store_ps((float *)&d, _mm_sub_ps(_mm_load_ps((float *)&v), _mm_load_ps(pos)));
            float zero = 0.0f;
            sq = d.x * d.x + d.y * d.y + zero * zero;
            float dist = sqrtf(sq);
            if (dist < bestDist)
            {
                bestIdx = (int)i;
                bestDist = dist;
            }
        }
        i++;
        off += 0x50;
    }
    if ((unsigned)bestIdx < stages.InlineSize())
    {
        return InlineGetOrDefault(stages, bestIdx);
    }
    return s_noEntry;
}

// FUNCTION: 0x0067CFA0
bool CCArea::IsSegmentClearExceptMover(void *from, void *to, void *controller, bool excludeCreatures)
{
    static const double s_segmentHeightOffset = 0.5000009999999975;
    if (scene != 0)
    {
        Physics::IPhysicsScene *ps = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
        if (ps != 0)
        {
            SegPoint pts[2];
            SegPoint &a = pts[0];
            SegPoint &b = pts[1];
            a.x = ((float *)from)[0];
            a.y = ((float *)from)[1];
            a.z = ((float *)from)[2];
            b.x = ((float *)to)[0];
            b.y = ((float *)to)[1];
            b.z = ((float *)to)[2];
            a.z = (float)(a.z + s_segmentHeightOffset);
            b.z = (float)(b.z + s_segmentHeightOffset);
            unsigned int mask = 0x2011124;
            if (!excludeCreatures)
            {
                mask = 0x2011134;
            }
            Math::CollisionOutputParameter out(0);
            if (!ps->RaycastClosestSegment((Physics::RaycastResult *)&out, (const float *)&b, (const float *)&a, mask,
                                           false))
            {
                return true;
            }
            if ((out.collisionMask & 0x10) != 0 && out.objectId == ((MovementPath *)controller)->parameters->moverId)
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0067D0F0
void CCArea::RemoveFromCreatureTree(void *creature)
{
    if (creatureTree != 0)
    {
        RemoveCreature(static_cast<KDCreatureNode *>(creatureTree), creature);
    }
}

// FUNCTION: 0x0067D110
void CCArea::StopVfxByKey(int key)
{
    for (unsigned int i = 0; i < PooledVfxCount(pooledVfx); ++i)
    {
        if (PooledVfxAt(pooledVfx, i)->key == key)
        {
            CCVisualEffect *effect = VfxManager::Get()->Find(PooledVfxAt(pooledVfx, i)->handle);
            if (effect != 0)
            {
                reinterpret_cast<CCObject *>(effect)->SetShownInRoom(0);
            }
            PooledVfxAt(pooledVfx, i)->free = 1;
            PooledVfxAt(pooledVfx, i)->key = -1;
            return;
        }
    }
}

typedef Messages::Private::MemberFunctionMessageHandler<CCArea, OnMinimapScaleChangedMessage, &CCArea::HandleMessage>
    MinimapScaleHandler;
template <> inline MinimapScaleHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCArea::*Callback)(const OnMinimapScaleChangedMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &CCArea::HandleMessage;
}

// FUNCTION: 0x0067D3B0
void CCArea::RegisterHandler_OnMinimapScaleChangedMessage()
{
    MinimapScaleHandler *h = new MinimapScaleHandler;
    if ((OnMinimapScaleChangedMessage::GetType::s_guard & 1) == 0)
    {
        OnMinimapScaleChangedMessage::GetType::s_guard |= 1;
        OnMinimapScaleChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&OnMinimapScaleChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x0067D6D0
void CCArea::RunAreaEventScript(void *event)
{
    RunEventScript(static_cast<CScriptEvent *>(event), &eventScriptName);
}

// FUNCTION: 0x0067D6F0
unsigned char CCArea::LoadPathfindExport(Resources *resource)
{
    bool result = false;
    Resources *res = resource;
    unsigned int size = res->Size();
    int imageStorage[2];
    Gff4::ImageView &image = *(Gff4::ImageView *)imageStorage;
    image.unk0 = (unsigned int)resource->Data();
    image.unk4 = size;
    if (image.unk0 != 0 && size > 0x1c && ((int *)image.unk0)[0] == 0x20464647 && ((int *)image.unk0)[1] == 0x302e3456)
    {
        Gff4::StructReader reader;
        image.GetRootStructReader(&reader);
        int tvBuf[4];
        void *field =
            ((Gff4::TemplateView *)reader.GetTemplateView(tvBuf))->FindFieldById(Gff4::FieldId::EnvAreaPathfindExport);
        if (field != 0)
        {
            Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
            if (world != 0)
            {
                this->resources.operator=(*resource);
                result = LoadPathfindGrid(this, world, reader, field, resource->GetName());
            }
        }
    }
    return result;
}

// FUNCTION: 0x0067DA40
int CCArea::ReadSoundList(unsigned int *areStruct, Gff4::BlockRef *saveStructPtr)
{
    unsigned int slot;
    CCArea *area = this;
    Gff4::BlockRef tmp;
    char listBuf[20];
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    list.block = 0;
    list.blockOffset = 0;
    list.offset = 0;
    elem.block = 0;
    elem.blockOffset = 0;
    elem.offset = 0;
    if (saveStructPtr->block == 0)
        goto fallback;
    {
        Gff4::BlockRef *r = saveStructPtr->GetStructListField(&tmp, Gff4::FieldId::SavegameAreaSounds);
        list.block = r->block;
        list.blockOffset = r->blockOffset;
        list.offset = r->offset;
        if (list.block != 0)
        {
            unsigned int count = list.GetListCount();
            for (unsigned int index = 0; index < count; ++index)
            {
                Gff4::BlockRef *e = (Gff4::BlockRef *)list.GetStructListElement(&tmp, index);
                elem.block = e->block;
                elem.blockOffset = e->blockOffset;
                elem.offset = e->offset;
                if (elem.block != 0)
                {
                    int id = GetDword(&elem, Gff4::FieldId::ObjectID, 0xffffffff);
                    CCSoundObject *obj = NewSound(id);
                    if (obj != 0)
                    {
                        if (obj->LoadFromSaveStruct(&elem))
                            obj->AddToArea(area);
                        else
                            delete obj;
                    }
                }
            }
            goto done;
        }
    }
fallback: {
    CResGFF *g = (CResGFF *)((char *)this + 0x18);
    if (g->GetList(listBuf, areStruct, "SoundList"))
    {
        slot = g->GetListCount(listBuf);
        unsigned int index = 0;
        if (index < slot)
        {
            do
            {
                unsigned int handle;
                if (g->GetListElement(&handle, (unsigned int *)listBuf, index) && g->GetStructType(&handle) == 6)
                {
                    int success;
                    unsigned int oid = g->ReadFieldDWORD(&handle, "ObjectId", &success, 0xffffffff);
                    CCSoundObject *obj = new CCSoundObject(oid);
                    if (obj != 0)
                    {
                        if (obj->LoadFromAreaStruct(static_cast<CResGFF *>(area), &handle))
                            obj->AddToArea(area);
                        else
                            delete obj;
                    }
                }
                index++;
            } while (index < slot);
        }
    }
}
done:
    return 1;
}

// FUNCTION: 0x0067DCB0
void CCArea::GetReverbPresetAtPoint(float *point, ECBase::ECString *outName)
{
    float *localPoint = point;
    ECBase::ECString *localOut = outName;
    unsigned int i = 0;
    unsigned int n = reverbTriggerIds.InlineSize();
    static float s_initialSmallestArea = 9999999.0f;
    float smallest = s_initialSmallestArea;
    ECBase::ECString best(reverbPreset);
    for (; i < n; ++i)
    {
        unsigned int id = reverbTriggerIds[i];
        CCTrigger *obj = g_clientExoApp->GetTriggerById(id);
        if (obj != 0)
        {
            CCTriggerAudioReverb *trig = obj->AsTriggerAudioReverb();
            if (trig != 0)
            {
                if (trig->ContainsPoint(localPoint))
                {
                    float minX, minY, maxX, maxY;
                    trig->GetBoundingBox(&minX, &minY, &maxX, &maxY);
                    float area = (maxY - minY) * (maxX - minX);
                    if (area < smallest)
                    {
                        smallest = area;
                        best = trig->reverbString;
                    }
                }
            }
        }
    }
    *localOut = best;
}

// FUNCTION: 0x0067DE40
int CCArea::ReadWaypointList(void *areStruct, Gff4::BlockRef *saveStructPtr)
{
    unsigned int elem;
    Gff4::BlockRef entry;
    Gff4::BlockRef list;
    int success;
    list.block = 0;
    list.blockOffset = 0;
    list.offset = 0;
    entry.block = 0;
    entry.blockOffset = 0;
    entry.offset = 0;

    if (saveStructPtr->block != 0)
    {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, Gff4::FieldId::SavegameAreaWaypoints);
        if (list.block != 0)
        {
            unsigned int count = list.GetListCount();
            unsigned int i = 0;
            if (count > 0)
            {
                do
                {
                    entry = *(Gff4::BlockRef *)list.GetStructListElement(&tmp, i);
                    if (entry.block != 0)
                    {
                        unsigned int id;
                        {
                            unsigned int def = -1;
                            id = entry.GetRawDword(Gff4::FieldId::ObjectID, &def);
                        }
                        CCWayPoint *p = new CCWayPoint(id);
                        if (p != 0)
                        {
                            if (p->Load(0, 0, &entry) == 0)
                            {
                                delete p;
                            }
                            else
                            {
                                p->SetLocation(this, &p->position, 0);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < count);
            }
            return 1;
        }
    }

    char listBuf[20];
    unsigned int idx;
    if (CResGFF::GetList(listBuf, (unsigned int *)areStruct, "WaypointList") != 0)
    {
        for (idx = 0; idx < CResGFF::GetListCount(listBuf); idx = idx + 1)
        {
            if (CResGFF::GetListElement(&elem, listBuf, idx) != 0 && CResGFF::GetStructType(&elem) == 5)
            {
                unsigned int id = CResGFF::ReadFieldDWORD(&elem, "ObjectId", &success, 0xffffffff);
                CCWayPoint *p = new CCWayPoint(id);
                if (p != 0)
                {
                    if (p->Load(static_cast<CResGFF *>(this), &elem, &entry) == 0)
                    {
                        delete p;
                    }
                    else
                    {
                        p->SetLocation(this, &p->position, 0);
                    }
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x0067E0D0
int CCArea::ReadAreaEffectList(void *areStruct, Gff4::BlockRef *saveStructPtr)
{
    unsigned int elem;
    Gff4::BlockRef list;
    Gff4::BlockRef entry;
    list.block = 0;
    list.blockOffset = 0;
    list.offset = 0;
    entry.block = 0;
    entry.blockOffset = 0;
    entry.offset = 0;

    if (saveStructPtr->block != 0)
    {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, Gff4::FieldId::SavegameAreaAOEs);
        if (list.block != 0)
        {
            elem = list.GetListCount();
            unsigned int i = 0;
            if (elem > 0)
            {
                do
                {
                    entry = *(Gff4::BlockRef *)list.GetStructListElement(&tmp, i);
                    if (entry.block != 0)
                    {
                        unsigned int id;
                        {
                            unsigned int def = -1;
                            id = entry.GetRawDword(Gff4::FieldId::ObjectID, &def);
                        }
                        CCAreaOfEffectObject *p = new CCAreaOfEffectObject(id);
                        if (p != 0)
                        {
                            if (p->ReadFields(0, 0, &entry) == 0)
                            {
                                delete p;
                            }
                            else
                            {
                                p->SetLocation(this, &p->position, 0);
                            }
                        }
                    }
                    i = i + 1;
                } while (i < elem);
            }
            return 1;
        }
    }

    char listBuf[20];
    unsigned int idx;
    if (CResGFF::GetList(listBuf, (unsigned int *)areStruct, "AreaEffectList") != 0)
    {
        for (idx = 0; idx < CResGFF::GetListCount(listBuf); idx = idx + 1)
        {
            if (CResGFF::GetListElement(&elem, reinterpret_cast<unsigned int *>(listBuf), idx) != 0 &&
                CResGFF::GetStructType((unsigned int *)&elem) == 0xd)
            {
                CCAreaOfEffectObject *p = new CCAreaOfEffectObject(0xffffffff);
                if (p != 0)
                {
                    if (p->ReadFields(static_cast<CResGFF *>(this), &elem, &entry) == 0)
                    {
                        delete p;
                    }
                    else
                    {
                        p->SetLocation(this, &p->position, 0);
                    }
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x0067E350
void CCArea::SelectFrameBufferEffects(void *source)
{
    Renderer::FrameBufferEffects *effects = this->frameEffects;
    if (source != 0)
    {
        Renderer::FrameBufferEffects *p = ((IRoomLayout *)source)->frameBufferEffects;
        if (p->effects.RawFirst() != 0)
        {
            long count = (char *)p->effects.RawLast() - (char *)p->effects.RawFirst();
            if ((unsigned)(count >> 2) > 0)
            {
                effects = p;
            }
        }
    }
    if (effects != 0 && effects != g_currentFrameBufferEffects)
    {
        effects->BlendValuesFrom(g_currentFrameBufferEffects, 2.0f);
    }
    g_currentFrameBufferEffects = effects;
}

// FUNCTION: 0x0067F180
void CCArea::HandleEvent(int type, int a2, void **p, int a4, int a5)
{
    if (type == 1)
    {
        if (p != 0)
        {
            g_pVirtualMachine->RunScriptSituation(p, CGameObject_data.Get(), 1);
        }
    }
    else if (p != 0)
    {
        RunAreaEventScript(p);
    }
}

// FUNCTION: 0x0067F1C0
void CCArea::RaiseAreaLoadSpecialEvent(CCPlayer *player, unsigned char saved)
{
    int day;
    unsigned int ms;
    if (player != 0)
    {
        EC::WorldTimer *timer = g_clientExoApp->worldTimer;
        timer->WorldTime(&day, &ms);
        CScriptEvent *event = new CScriptEvent();
        CCCreature *creature = player->GetControlledCreature();
        event->type = saved ? ScriptConst::EVENT_TYPE_AREALOADSAVE_SPECIAL : ScriptConst::EVENT_TYPE_AREALOAD_SPECIAL;
        if (creature != 0)
        {
            event->creator = creature->CGameObject_data.Get();
        }
        HandleEvent(10, player->playerId, (void **)event, day, ms);
    }
}

// FUNCTION: 0x0067F290
bool CCArea::LoadLayout(void *are_gff)
{
    int success = 0;
    layoutName = ReadFieldCExoString(are_gff, "Layout", &success, L"");
    if (g_clientExoApp->GetModule() != 0 && !g_clientExoApp->GetModule()->unk174)
    {
        ECBase::ECString rim = layoutName + L".rim";
        ECResMan::Manager()->LoadRim(&rim, false, 0, 0, -1, -1, -1);
    }
    EC::ChunkManager *layout = chunkManager_658;
    if (layout != 0)
    {
        unsigned int id = CGameObject_data.Get();
        bool loaded = layout->Load(&layoutName, id);
        Resources res(layout->res420);
        if (loaded)
        {
            LoadPathfindExport(&res);
            LoadLevelPhysics(&res);
        }
        return loaded;
    }
    return false;
}

// FUNCTION: 0x0067F420
bool CCArea::AddWaitingObjects()
{
    CCArea *self = this;
    bool placeableMoved = false;
    unsigned int count;
    unsigned int i = 0;
    CCPlaceable *pl;
    CCCreature *cr;

    ECBase::ECDynArray<CCPlaceable *> *arr =
        reinterpret_cast<ECBase::ECDynArray<CCPlaceable *> *>(&self->waitingPlaceables);
    CCPlaceable **pv = arr->RawFirst();
    if (pv == 0)
        (volatile unsigned int &)count = 0;
    else
        (volatile unsigned int &)count = arr->InlineSize();
    if (i < count)
    {
        do
        {
            CCPlaceable **entry = &(*arr)[i];
            pl = *entry;
            pl->UpdateModelLoads();
            if (pl->loadFinished != 0)
            {
                pl->SetLocation(self, &pl->position, 0);
                arr->RemoveAt(i);
                count--;
            }
            else
            {
                placeableMoved = true;
                i++;
            }
        } while (i < count);
    }
    bool creatureMoved = false;
    ECBase::ECDynArray<CCCreature *> *carr =
        reinterpret_cast<ECBase::ECDynArray<CCCreature *> *>(&self->waitingCreatures);
    i = 0;
    CCCreature **cv = carr->RawFirst();
    if (cv == 0)
        (volatile unsigned int &)count = 0;
    else
        (volatile unsigned int &)count = carr->InlineSize();
    if (i < count)
    {
        do
        {
            CCCreature **entry = &(*carr)[i];
            cr = *entry;
            if (cr->pendingAppearance != 0)
                cr->UpdateModelLoads();
            if (placeableMoved || cr->pendingAppearance != 0)
            {
                creatureMoved = true;
                i++;
            }
            else
            {
                Math::Vector4f p;
                p.x = cr->position.x;
                p.y = cr->position.y;
                p.z = cr->position.z;
                cr->SetLocation(self, &p, 0);
                carr->RemoveAt(i);
                count--;
            }
        } while (i < count);
    }
    return placeableMoved || creatureMoved;
}

// FUNCTION: 0x0067F5C0
void CCArea::SetFocusObject(void *object)
{
    if (scene != 0)
    {
        scene->SetFocusObject((unsigned int)object);
        SelectFrameBufferEffects(object);
    }
}

// FUNCTION: 0x0067F5F0
void CCArea::DestroyOwnedObjects()
{
    while (ownedObjects.InlineSize() != 0)
    {
        CGameObject *obj = *InlineGetOrDefault(ownedObjects, 0);
        ownedObjects.RemoveAt(0);
        delete obj;
    }
}

// FUNCTION: 0x0067F9E0
void CCArea::RegisterMessageHandlers()
{
    CCArea *self = (CCArea *)MessageRegistry::Get();
    self->RegisterHandler_OnMinimapScaleChangedMessage();
}

// FUNCTION: 0x0067FAF0
void CCArea::UnregisterEventListener(unsigned int listener_id, int event_id)
{
    void *pvVar1 = FindEventListenerEntry(event_id);
    if (pvVar1 != 0)
    {
        event_id = listener_id;
        ((ECBase::ECDynArray<int> *)((char *)pvVar1 + 4))->RemoveValue(event_id);
    }
}

// FUNCTION: 0x0067FB20
void CCArea::DestroyMobileObject(unsigned int id)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj)
    {
        delete obj;
    }
    if (creatures.VectorContains(id))
    {
        creatures.RemoveValue(id);
    }
}

// FUNCTION: 0x0067FB70
void CCArea::RemoveFromStaticObjectList(unsigned int id)
{
    staticObjectIds.RemoveValue(id);
}

// FUNCTION: 0x0067FB90
void CCArea::DestroyAllMobileObjects()
{
    while (creatures.InlineSize() != 0)
    {
        DestroyMobileObject(*InlineGetOrDefault(creatures, 0));
    }
}

// FUNCTION: 0x0067FC10
void CCArea::RemoveFromObjectLists(unsigned int objectId)
{
    if (objectIds.VectorContains(objectId))
    {
        objectIds.RemoveValue(objectId);
    }
    bool found = creatures.VectorContains(objectId);
    unsigned int id = *(volatile unsigned int *)&objectId;
    if (found)
    {
        RemoveFromMobileObjectList(id);
    }
    if (staticObjectIds.VectorContains(objectId))
    {
        RemoveFromStaticObjectList(id);
    }
}

// FUNCTION: 0x0067FEC0
unsigned int CCArea::ObjectPassesSearchFilter(CCObject *candidate, unsigned int type_mask, ECBase::ECString *tag,
                                              int group, CCObject *source, int hostility, int living, int perceived)
{
    unsigned int result = 0;
    if (candidate && ((unsigned char)static_cast<SEffectsHolder *>(candidate)->IsActive() || tag->size()) &&
        (type_mask & (1u << (candidate->objectType - 1))))
    {
        result = 1;
        if (tag->size())
        {
            if (!candidate->tagText.EqualsNoCase(tag))
                result = 0;
        }
        if (result && group != -1 && candidate->groupId != group)
            result = 0;
        if (result)
        {
            if (hostility && source)
            {
                result = (unsigned int)g_clientExoApp->groupHostility;
                if (!candidate->GetCreature() || !source->GetCreature() || !result)
                    result = 0;
                else
                    result =
                        ((GroupHostility *)result)->IsCreatureHostile(candidate->GetCreature(), source->GetCreature());
            }
            if (result && living)
                result = candidate->ForScript_IsDead() == 0;
            if (result && perceived)
            {
                int key = (int)candidate->CGameObject_data.Get();
                CCCreature *c = source->GetCreature();
                result = c->perceivedIds.Contains(&key) ? 1 : 0;
            }
        }
    }
    return result;
}

// FUNCTION: 0x006800F0
int CCArea::IsEventTypeEnabled(int eventType)
{
    return disabledEvents.count(eventType) == 0;
}

// FUNCTION: 0x00681F50
ECBase::ECDynArray<unsigned char> CCArea::ReadSavedAreaMap(Gff4::BlockRef saved)
{
    ECBase::ECDynArray<unsigned char> result(0);
    if (saved.block && saved.HasField(Gff4::FieldId::SavegameAreaMap))
    {
        Gff4::BlockRef list;
        saved.GetStructFieldRef(&list, Gff4::FieldId::SavegameAreaMap);
        if (list.block)
        {
            unsigned int size = list.GetListCount();
            ((Core::AreaVectorOps *)&result)->VectorReserveIfLarger<unsigned char>(size);
            for (unsigned int i = 0; i < size; ++i)
            {
                unsigned char value = list.GetListElementByte(i);
                result.push_back(value);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00682020
void CCArea::UpdateTriggersAtListener(void *position)
{
    soundsRegionsAtListener.FUN_005198D0(false);
    unsigned int n = volumeTriggerIds.InlineSize();
    for (unsigned int i = 0; i < n; i++)
    {
        CCTrigger *t = g_clientExoApp->GetTriggerById(*InlineGetOrDefault(volumeTriggerIds, i));
        if (t && t->ContainsPoint(static_cast<const float *>(position)))
            soundsRegionsAtListener.push_back(*InlineGetOrDefault(volumeTriggerIds, i));
    }
    static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersBefore)->FUN_005198D0(false);
    std::vector<unsigned int> *tmp = reverbTriggersBefore;
    reverbTriggersBefore = reverbTriggersNow;
    reverbTriggersNow = tmp;
    n = reverbTriggerIds.InlineSize();
    for (unsigned int i = 0; i < n; i++)
    {
        if (soundsRegionsAtListener.VectorContains(*InlineGetOrDefault(reverbTriggerIds, i)))
        {
            unsigned int *p = InlineGetOrDefault(reverbTriggerIds, i);
            PushBackInline(reverbTriggersNow, p);
        }
        else
        {
            CCTrigger *t = g_clientExoApp->GetTriggerById(*InlineGetOrDefault(reverbTriggerIds, i));
            if (t && t->ContainsPoint(static_cast<const float *>(position)))
            {
                unsigned int *p = InlineGetOrDefault(reverbTriggerIds, i);
                reverbTriggersNow->push_back(*p);
            }
        }
    }
    n = static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersNow)->InlineSize();
    for (unsigned int i = 0; i < n; i++)
    {
        ECBase::ECDynArray<unsigned int> *nowArr = static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersNow);
        if (!static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersBefore)
                 ->VectorContains(*InlineGetOrDefault(*nowArr, i)))
        {
            CGameObject *o = g_clientExoApp->GetGameObjectById(
                *InlineGetOrDefault(*static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersNow), i));
            if (o)
                reinterpret_cast<CCTrigger *>(o->AsTrigger())->OnEnter(true);
        }
    }
    n = static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersBefore)->InlineSize();
    for (unsigned int i = 0; i < n; i++)
    {
        ECBase::ECDynArray<unsigned int> *beforeArr =
            static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersBefore);
        if (!static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersNow)
                 ->VectorContains(*InlineGetOrDefault(*beforeArr, i)))
        {
            CGameObject *o = g_clientExoApp->GetGameObjectById(
                *InlineGetOrDefault(*static_cast<ECBase::ECDynArray<unsigned int> *>(reverbTriggersBefore), i));
            if (o)
                reinterpret_cast<CCTrigger *>(o->AsTrigger())->OnExit(true);
        }
    }
}

// FUNCTION: 0x006823F0
void CCArea::AddToStaticObjectList(unsigned int id)
{
    ECBase::ECDynArray<unsigned int> *ids = &staticObjectIds;
    if (ids->IndexOf(id) == -1)
    {
        ids->push_back(id);
    }
}

// FUNCTION: 0x00682420
void CCArea::AddToMobileObjectList(unsigned int objectId)
{
    if (creatures.IndexOf(objectId) == -1)
    {
        creatures.push_back(objectId);
    }
}

namespace
{
// Engine object type ordinals. ObjectPassesSearchFilter converts these to script bitmasks.
enum AreaObjectType
{
    AreaObjectTypeStore = 5,
    AreaObjectTypeCreature = 6,
    AreaObjectTypeItem = 7,
    AreaObjectTypeTrigger = 8,
    AreaObjectTypeProjectile = 9,
    AreaObjectTypePlaceable = 10,
    AreaObjectTypeAreaOfEffectObject = 12,
    AreaObjectTypeWaypoint = 13,
    AreaObjectTypeSound = 15,
};
} // namespace

// FUNCTION: 0x00682450
void CCArea::AddToObjectLists(volatile unsigned int objectId)
{
    unsigned int id = objectId;
    CCObject *obj = GetCCObjectById(id);
    if (obj != 0)
    {
        switch (obj->objectType)
        {
        case AreaObjectTypeCreature:
        case AreaObjectTypeItem:
        case AreaObjectTypeProjectile:
            AddToMobileObjectList(id);
            break;
        case AreaObjectTypeStore:
        case AreaObjectTypeTrigger:
        case AreaObjectTypePlaceable:
        case AreaObjectTypeAreaOfEffectObject:
        case AreaObjectTypeWaypoint:
        case AreaObjectTypeSound:
            AddToStaticObjectList(id);
            break;
        default:
            break;
        }
        union {
            float x;
            unsigned int index;
        } slot;
        slot.x = obj->position.x;
        if (FindObjectIndexByX(&slot.index, slot.x) != 0)
        {
            objectIds.InsertAt(*(unsigned int *)&objectId, slot.index);
            return;
        }
        objectIds.push_back(*(unsigned int *)&objectId);
    }
}

// Out of line in the exe (0x006F1340, 0x006CE860); their bodies are visible
// here, as in the original unit.
template <>
inline __declspec(noinline) void std::vector<EventListenerEntry *>::push_back(EventListenerEntry *const &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template <>
inline __declspec(noinline) void ECBase::ECDynArray<EventListenerEntry *>::InsertAt(EventListenerEntry *const &value,
                                                                                    unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// FUNCTION: 0x00682930
void CCArea::RegisterEventListener(unsigned int listener, int eventType)
{
    EventListenerEntry *entry = FindEventListenerEntry(eventType);
    if (entry == 0)
    {
        entry = reinterpret_cast<EventListenerEntry *>(new EventListener());
        entry->eventId = eventType;
        for (unsigned int i = 0; i < eventListeners.size(); ++i)
        {
            EventListenerEntry *cur = eventListeners[i];
            if (cur != 0 && eventType < static_cast<int>(cur->eventId))
            {
                eventListeners.InsertAt(entry, i);
                goto done;
            }
        }
        eventListeners.push_back(entry);
    }
done:
    // the exe inlines VC8's push_back with an inline size(); this unit has
    // std::vector<int>::size() out of line
    reinterpret_cast<std::vector<long> &>(entry->objects).push_back(listener);
}

// FUNCTION: 0x00682A70
int CCArea::ReadAreaFields(unsigned *are_gff)
{
    int success;
    unsigned element;
    struct
    {
        unsigned handle;
        char label[16];
    } list;
    CResGFF *gff = (CResGFF *)((char *)this + 0x18);
    static_cast<int *>(idInfo)[0] = gff->ReadFieldINT(are_gff, "ID", &success, 0);
    static_cast<int *>(idInfo)[1] = gff->ReadFieldINT(are_gff, "Creator_ID", &success, 0);
    static_cast<int *>(idInfo)[2] = gff->ReadFieldDWORD(are_gff, "Version", &success, 0);
    comments = gff->ReadFieldCExoString(are_gff, "Comments", &success, L"");

    if (gff->GetList(&list, are_gff, "Expansion_List") == 1)
    {
        int count = gff->GetListCount(&list);
        for (int i = 0; i < count; ++i)
        {
            gff->GetListElement(&element, &list, i);
            ExpansionEntry *expansion = new ExpansionEntry;
            if (!expansion)
                return 0;
            expansion->id = gff->ReadFieldINT(&element, "Expansion_ID", &success, 0);
            reinterpret_cast<AIEventList *>(&expansions)->PushBack(expansion);
        }
    }

    ECBase::ECString script;
    gff->ReadFieldCResRef(are_gff, "OnHeartbeat", &success, CResRef("")).ToString(&script);
    gff->ReadFieldCResRef(are_gff, "OnUserDefined", &success, CResRef("")).ToString(&script);
    gff->ReadFieldCResRef(are_gff, "OnEnter", &success, CResRef("")).ToString(&script);
    gff->ReadFieldCResRef(are_gff, "OnExit", &success, CResRef("")).ToString(&script);
    gff->ReadFieldCResRef(are_gff, "ScriptResRefID", &success, CResRef("")).ToString(&script);

    eventScriptName = script;
    CopyLocString(areaName, gff->ReadFieldCExoLocString(are_gff, "Name", &success, LocString()));
    nameAttribute.Set(*areaName.GetText());

    ECBase::ECString rawTag = gff->ReadFieldCExoString(are_gff, "Tag", &success, L"");
    tag = rawTag.ToIdentifier();

    flags = gff->ReadFieldDWORD(are_gff, "Flags", &success, 0);
    const unsigned previousNoRest = noRest;
    noRest = gff->ReadFieldBYTE(are_gff, "NoRest", &success, (unsigned char)previousNoRest);
    loadScreenId = gff->ReadFieldWORD(are_gff, "LoadScreenID", &success, 0);

    if (gff->GetList(&list, are_gff, "StageList") == 1)
    {
        int count = gff->GetListCount(&list);
        for (int i = 0; i < count; ++i)
        {
            gff->GetListElement(&element, &list, i);
            StageEntry entry;
            entry.position.x = gff->ReadFieldFLOAT(&element, "XPosition", &success, 0);
            entry.position.y = gff->ReadFieldFLOAT(&element, "YPosition", &success, 0);
            entry.position.z = gff->ReadFieldFLOAT(&element, "ZPosition", &success, 0);

            Quaternion q(0, 0, 0, 1);
            q.x = gff->ReadFieldFLOAT(&element, "XOrientation", &success, 0);
            q.y = gff->ReadFieldFLOAT(&element, "YOrientation", &success, 0);
            q.z = gff->ReadFieldFLOAT(&element, "ZOrientation", &success, 0);
            q.w = gff->ReadFieldFLOAT(&element, "WOrientation", &success, 1);

            AxisVector3 out;
            const Vector3 &direction = *q.GetYAxis(reinterpret_cast<Vector3 *>(&out));
            entry.direction.x = direction.x;
            entry.direction.y = direction.y;
            entry.direction.z = direction.z;

            ResRef resource = gff->ReadFieldCResRef(&element, "TemplateResRef", &success, CResRef(""));
            resource.ToString(&entry.resource);
            entry.resource.append(L".stg");
            entry.tag = gff->ReadFieldCExoString(&element, "Tag", &success, L"");
            stages.push_back(entry);
        }
    }

    northAttribute.Set(gff->ReadFieldINT(are_gff, "North", &success, 0));
    reverbPreset = gff->ReadFieldCExoString(are_gff, "ReverbPreset", &success, L"");
    musicPreset = gff->ReadFieldCExoString(are_gff, "MusicPreset", &success, L"");

    return 1;
}

#include "Gff4/BlockRef.h"
namespace Math
{
bool __cdecl IsWithinTolerance(float a, float b, float tolerance);
}

// FUNCTION: 0x00683380
int CCArea::ReadPlaceableList(unsigned int *areStruct, Gff4::BlockRef *saveStructPtr)
{
    Gff4::BlockRef list;
    Gff4::BlockRef item;
    list.block = 0;
    list.blockOffset = 0;
    list.offset = 0;
    item.block = 0;
    item.blockOffset = 0;
    item.offset = 0;
    Gff4::BlockRef temp;
    unsigned int handle;
    int success;
    char gffList[20];

    if (saveStructPtr->block)
    {
        list = *saveStructPtr->GetStructListField(&temp, 0x3e8a);
        if (list.block)
        {
            unsigned int count = list.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                item = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&temp, i));
                if (!item.block)
                    continue;
                int id = item.GetRawDword(0x17, ~0u);
                CCPlaceable *placeable = new CCPlaceable(id);
                if (!placeable)
                    continue;
                placeable->noObjectId = 0;
                if (!placeable->LoadFromAreaInstance(0, 0, &item, 1, 0))
                {
                    delete placeable;
                    continue;
                }
                int room1 = -1, room2 = -1;
                if (GetList(gffList, areStruct, "PlaceableList"))
                {
                    for (unsigned int j = 0; j < GetListCount(gffList); ++j)
                    {
                        if (GetListElement(&handle, gffList, j) && GetStructType(&handle) == 9)
                        {
                            float x = ReadFieldFLOAT(&handle, "XPosition", &success, 0.0f);
                            float y = ReadFieldFLOAT(&handle, "YPosition", &success, 0.0f);
                            float placeableX = placeable->position.x;
                            if (!(x + 9.999999974752427e-07 < placeableX) && x - 9.999999974752427e-07 <= placeableX &&
                                Math::IsWithinTolerance(y, placeable->position.y, 9.999999974752427e-07f))
                            {
                                int r1 = placeable->roomId1;
                                room1 = ReadFieldINT(&handle, "RoomID1", &success, r1);
                                int r2 = placeable->roomId2;
                                room2 = ReadFieldINT(&handle, "RoomID2", &success, r2);
                                break;
                            }
                        }
                    }
                }
                int *rooms = &placeable->roomId1;
                rooms[0] = room1;
                rooms[1] = room2;
                waitingPlaceables.push_back(placeable);
                if (placeable->trapFlag)
                    reinterpret_cast<std::vector<unsigned long> &>(trapIds).push_back(
                        placeable->CGameObject_data.Get());
            }
            return 1;
        }
    }
    if (GetList(gffList, areStruct, "PlaceableList"))
    {
        for (unsigned int i = 0; i < GetListCount(gffList); ++i)
        {
            if (GetListElement(&handle, gffList, i) && GetStructType(&handle) == 9)
            {
                CCPlaceable *placeable = new CCPlaceable(-1);
                if (!placeable)
                    continue;
                placeable->noObjectId = 0;
                if (!placeable->LoadFromAreaInstance(this, &handle, &item, 1, 0))
                {
                    delete placeable;
                }
                else
                {
                    waitingPlaceables.push_back(placeable);
                    if (placeable->trapFlag)
                        reinterpret_cast<std::vector<unsigned long> &>(trapIds).push_back(
                            placeable->CGameObject_data.Get());
                }
            }
        }
    }
    return 1;
}

#include "CClientOptions.h"

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x00683820
int CCArea::ReadCreatureList(unsigned int *areStruct, Gff4::BlockRef *saveStructPtr)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    Gff4::BlockRef empty;
    list.block = 0;
    list.blockOffset = 0;
    list.offset = 0;
    elem.block = 0;
    elem.blockOffset = 0;
    elem.offset = 0;
    empty.block = 0;
    empty.blockOffset = 0;
    empty.offset = 0;

    if (g_ClientOptions->graphicsDetailLevel.Get() >= 2)
    {
        importanceFilter = 1;
    }
    else
    {
        importanceFilter = 0;
    }
    int areaMinImportance = importanceFilter;
    int saveMinImportance = -1;
    int areaMode = 0;
    int saveMode = -1;
    if (saveStructPtr->block != 0)
    {
        Gff4::BlockRef tmp;
        list = *saveStructPtr->GetStructListField(&tmp, Gff4::FieldId::SavegameAreaCreatures);
        int savedFilter = -1;
        if (saveStructPtr->HasField(Gff4::FieldId::SavegameAreaMinCreatureImportance) &&
            !saveStructPtr->IsFieldUnset(Gff4::FieldId::SavegameAreaMinCreatureImportance))
        {
            savedFilter = saveStructPtr->GetRawDword(Gff4::FieldId::SavegameAreaMinCreatureImportance, 0xffffffffU);
        }
        if (savedFilter == 1)
        {
            saveMinImportance = importanceFilter;
            saveMode = 0;
            areaMinImportance = -1;
            areaMode = -1;
        }
        else if (savedFilter == 0)
        {
            saveMinImportance = 0;
            saveMode = 0;
            if (importanceFilter == 1)
            {
                areaMinImportance = 1;
                areaMode = 1;
            }
            else if (importanceFilter == 0)
            {
                areaMinImportance = -1;
                areaMode = -1;
            }
        }
        else if (savedFilter == -1)
        {
            saveMinImportance = 1;
            importanceFilter = -1;
            saveMode = 0;
            areaMinImportance = -1;
            areaMode = -1;
        }
        if (list.block != 0)
        {
            unsigned int count = list.GetListCount();
            for (unsigned int i = 0; i < count; i++)
            {
                elem = *(Gff4::BlockRef *)list.GetStructListElement(&tmp, i);
                if (elem.block != 0)
                {
                    unsigned int id = elem.GetRawDword(Gff4::FieldId::ObjectID, 0xffffffffU);
                    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
                    if (creature == 0)
                    {
                        int importance = elem.GetRawDword(Gff4::FieldId::SavegameObjectImportance, 0xffffffffU);
                        if (importance == -1 || ImportanceFilterMatches(importance, saveMinImportance, saveMode))
                        {
                            creature = new CCCreature(id, 0, 1);
                            if (creature != 0)
                            {
                                if (creature->Load(0, 0, &elem, 1) == 0)
                                {
                                    delete creature;
                                }
                                else if (g_clientExoApp->GetParty()->IsInPartyPool(creature->CGameObject_data.Get()) ==
                                         0)
                                {
                                    reinterpret_cast<ECBase::ECDynArray<CCCreature *> &>(waitingCreatures)
                                        .push_back(creature);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (areaMinImportance != -1)
    {
        char listBuf[20];
        unsigned int structHandle;
        if (CResGFF::GetList(listBuf, areStruct, "CreatureList") != 0)
        {
            for (unsigned int i = 0; i < CResGFF::GetListCount(listBuf); i++)
            {
                if (CResGFF::GetListElement(&structHandle, listBuf, i) != 0 &&
                    CResGFF::GetStructType(&structHandle) == 4)
                {
                    int success = 1;
                    int importance = CResGFF::ReadFieldINT(&structHandle, "Importance", &success, 0);
                    if (success != 0 && ImportanceFilterMatches(importance, areaMinImportance, areaMode))
                    {
                        Stub::NoOp(9);
                        CCCreature *creature = new CCCreature(-1, 0, 1);
                        Stub::NoOp(9);
                        if (creature != 0)
                        {
                            if (creature->Load(static_cast<CResGFF *>(this), &structHandle, &empty, 1) == 0)
                            {
                                delete creature;
                            }
                            else
                            {
                                reinterpret_cast<ECBase::ECDynArray<CCCreature *> &>(waitingCreatures)
                                    .push_back(creature);
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x00685100
void CCArea::GetDoorsBetweenRooms(unsigned int roomA, unsigned int roomB, std::vector<void *> *outDoors)
{
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB)
    {
        lo = roomA;
        hi = roomB;
    }
    else
    {
        lo = roomB;
        hi = roomA;
    }
    RoomDoorKey key = {lo, hi};
    DoorMap::Iterator found;
    CopyIterator(found, doorsBetweenRooms.TryFind(key));
    if (!found.valid)
    {
        return;
    }
    ECBase::ECDynArray<unsigned int> *doors = doorsBetweenRooms.ValuePtr(found);
    for (unsigned int idx = 0; idx < doors->size(); ++idx)
    {
        void *door = g_clientExoApp->GetPlaceableById((*doors)[idx]);
        if (door != 0)
        {
            outDoors->push_back(door);
        }
    }
}

// FUNCTION: 0x006851D0
bool CCArea::RaycastAllSegmentWalk(__m128 *a, __m128 *b, __m128 *outA, __m128 *outB, HitInfo *info)
{
    *outA = *a;
    *outB = *b;
    if (scene == 0)
        return true;
    Physics::IPhysicsScene *ps = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
    if (ps == 0)
        return true;
    Frame frame;
    ECBase::ECDynArray<Math::CollisionOutputParameter> &hits = frame.hits;
    ps->RaycastAllSegment(&hits, (const float *)a, (const float *)b, 0x24, 0, false);
    if (hits.Count() != 0)
    {
        unsigned count = hits.Count();
        unsigned idx = count - 1;
        Math::CollisionOutputParameter *p = GetHit(hits, 0);
        Pos3 tmp;
        SegmentVector &vv = frame.vv;
        SegmentVector *v = &vv;
        tmp.x = p->pointX;
        tmp.y = p->pointY;
        tmp.z = p->pointZ;
        v->CopyXYZ(&tmp);
        *outA = *(__m128 *)&vv;

        p = hits.RawFirst();
        if (p)
        {
            unsigned n = hits.RawLast() - p;
            if (idx < n)
                p += idx;
            else
                p = &g_collisionOutputParameter;
        }
        else
            p = &g_collisionOutputParameter;
        tmp.x = p->pointX;
        tmp.y = p->pointY;
        tmp.z = p->pointZ;
        v->CopyXYZ(&tmp);
        *outB = *(__m128 *)&vv;

        if (info != 0)
        {
            Math::CollisionOutputParameter *e = &hits.ElementAt(0);
            tmp.x = e->pointX;
            tmp.y = e->pointY;
            tmp.z = e->pointZ;
            v->CopyXYZ(&tmp);
            info->pos.x = v->x;
            info->pos.y = v->y;
            info->pos.z = v->z;
            *(volatile unsigned *)&info->flags |= 1;
            e = &hits.ElementAt(0);
            tmp.x = e->normalX;
            tmp.y = e->normalY;
            tmp.z = e->normalZ;
            v->CopyXYZ(&tmp);
            info->normal.x = v->x;
            info->normal.y = v->y;
            info->normal.z = v->z;
            *(volatile unsigned *)&info->flags |= 2;
            info->unk20 = hits.ElementAt(0).collisionMask;
            info->flags |= 4;
            int value = hits.ElementAt(0).ownerSimulatable;
            info->flags |= 8;
            info->unk24 = value;
            info->unk40 = 1;
            info->unk44 = 1;
        }
        return false;
    }
    return true;
}

// FUNCTION: 0x00685790
int CCArea::WalkSegment(const Vector3 &start, const Vector3 &end, float height,
                        Math::CollisionOutputParameter *collision)
{
    SegPoint firstHit;
    SegPoint hit;
    SegPoint pos;
    SegPoint target;
    float clearance;
    int done = 0;
    bool found = done != 0;

    pos.x = start.x;
    pos.y = start.y;
    pos.z = start.z;
    target.x = end.x;
    target.y = end.y;
    target.z = end.z;
    hit.x = 0.0f;
    hit.y = 0.0f;

    int result = 1;
    for (;;)
    {
    retry:
        _ReadWriteBarrier();
        if (done)
            break;
        double startZ = *(volatile float *)&pos.z;
        double raise = *(volatile float *)&height;
        pos.z = startZ + raise;
        target.z = raise + raise + target.z;
        target.z = GroundHeight(&target, &found, reinterpret_cast<void *>(done));
        if (!found)
        {
            target.z = end.z;
        }
        target.z = target.z + height;
        clearance = GetGridClearance((int)&pos);
        if (pos.z < target.z && target.z - pos.z > clearance)
        {
            target.z = clearance + pos.z;
        }
        if (!RaycastAllSegmentWalk((__m128 *)&pos, (__m128 *)&target, (__m128 *)&firstHit, (__m128 *)&hit,
                                   (HitInfo *)collision))
        {
            result = -1;
            break;
        }
        if (!(Within(target.x, hit.x) && Within(target.y, hit.y)))
            goto retry;
        done = 1;
        _ReadWriteBarrier();
    }
    return result;
}

// FUNCTION: 0x00685920
int CCArea::WalkLine(const Vector3 &start, const Vector3 &end, const float &width, float height,
                     Math::CollisionOutputParameter *collision)
{
    struct Work
    {
        int reserved[2];
        union {
            const float *width;
            float scale;
        };
        Math::CollisionOutputParameter *collision;
        __declspec(align(16)) SegPoint perpendicular, direction, temporary;

        static __forceinline SegPoint &Add(SegPoint &out, const Vector3 &a, const SegPoint &b)
        {
            *reinterpret_cast<__m128 *>(&out) =
                _mm_add_ps(*reinterpret_cast<const __m128 *>(&a), *reinterpret_cast<const __m128 *>(&b));
            return out;
        }
        static __forceinline SegPoint &Subtract(SegPoint &out, const Vector3 &a, const SegPoint &b)
        {
            *reinterpret_cast<__m128 *>(&out) =
                _mm_sub_ps(*reinterpret_cast<const __m128 *>(&a), *reinterpret_cast<const __m128 *>(&b));
            return out;
        }
        static __forceinline SegPoint &Subtract(SegPoint &out, const Vector3 &a, const Vector3 &b)
        {
            *reinterpret_cast<__m128 *>(&out) =
                _mm_sub_ps(*reinterpret_cast<const __m128 *>(&a), *reinterpret_cast<const __m128 *>(&b));
            return out;
        }
        __forceinline void ScalePerpendicular(float tangentX)
        {
            scale = *width;
            perpendicular.x = static_cast<volatile float &>(perpendicular.x) * scale;
            perpendicular.y = scale * tangentX;
            perpendicular.z = 0.0 * scale;
        }
        __forceinline void PrepareOffset()
        {
            direction.z = 0.0f;
            *reinterpret_cast<__m128 *>(&direction) = *reinterpret_cast<const __m128 *>(Vector3::Normalized(
                reinterpret_cast<Vector3 *>(&temporary), reinterpret_cast<const Vector3 *>(&direction)));
        }
        __forceinline Work(const float *w, Math::CollisionOutputParameter *c) : width(w), collision(c)
        {
        }
    } work(&width, collision);

    Work::Subtract(work.direction, end, start);
    work.PrepareOffset();
    work.perpendicular.x = -work.direction.y;
    work.ScalePerpendicular(work.direction.x);
    Vector3::DivideScalar(&work.direction, &work.perpendicular, 2.0f);

    int result = WalkSegment(start, end, height, work.collision);
    if (result == 1)
    {
        result = WalkSegment(*reinterpret_cast<const Vector3 *>(&Work::Add(work.temporary, start, work.direction)),
                             *reinterpret_cast<const Vector3 *>(&Work::Add(work.perpendicular, end, work.direction)),
                             height, work.collision);
        if (result == 1)
        {
            result = WalkSegment(
                *reinterpret_cast<const Vector3 *>(&Work::Subtract(work.perpendicular, start, work.direction)),
                *reinterpret_cast<const Vector3 *>(&Work::Subtract(work.temporary, end, work.direction)), height,
                work.collision);
        }
    }
    return result;
}

namespace
{
enum CreatureTreeNodeType
{
    CreatureTreeLeaf = 0,
    CreatureTreeBranch = 1,
};
} // namespace

// FUNCTION: 0x00685A60
IKDNode *CCArea::AllocCreatureTreeNode(int type)
{
    ECBase::ECDynArray<IKDNode *> &pool = nodePools[type];
    IKDNode *node;
    if (treeNodesUsed[type] < pool.InlineSize())
    {
        node = *InlineGetOrDefault(pool, treeNodesUsed[type]);
    }
    else
    {
        KDCreatureNode *leaf = 0;
        KDCreatureBranch *branchNode = 0;
        switch (type)
        {
        case CreatureTreeLeaf:
            leaf = new KDCreatureNode();
            break;
        case CreatureTreeBranch:
            branchNode = new KDCreatureBranch();
            break;
        default:
            return 0;
        }
        node = type == CreatureTreeLeaf ? static_cast<IKDNode *>(leaf) : branchNode;
        IKDNode *entry = node;
        pool.push_back(entry);
    }
    ++treeNodesUsed[type];
    return node;
}

// FUNCTION: 0x00685B50
int CCArea::SpatialQueryNode(IKDNode *node, std::vector<CreatureTreeEntry> *result, RoomMask *roomMask,
                             const Math::Vector4f *center, float radius2)
{
    union {
        CreatureTreeEntry e;
        int axis;
    };
    if (node->vf04() == 0)
    {
        ((KDCreatureNode *)node)->GetEntry((unsigned int *)&e);
        CCCreature *obj = (CCCreature *)e.unk0[0];
        _ReadWriteBarrier();
        if (obj != 0)
        {
            CRoom *room = obj->room;
            if (!(e.unk0[1] & 1) && (e.unk0[1] & 4) && room != 0 &&
                roomMask->Intersects((unsigned __int64 *)&room->masks))
            {
                float d = Math::Vector4f::DistanceSquared(&obj->position, center);
                queryLeavesTested++;
                if (d <= radius2)
                {
                    result->push_back(e);
                    return 1;
                }
                return 0;
            }
            queryLeavesRejected++;
        }
        return 0;
    }
    KDCreatureBranch *br = (KDCreatureBranch *)node;
    RoomMask *const mask = roomMask;
    if (reinterpret_cast<RoomMask *>(br->roomMask)->IntersectsRoomMask(mask))
    {
        axis = 1;
        float split = 0.0f;
        br->GetSplit(&axis, &split);
        float diff;
        if (axis == 0)
            diff = split - center->x;
        else
            diff = split - center->y;
        queryBranchesVisited++;
        float d2 = diff * diff;
        int r;
        if (diff >= 0.0f)
        {
            r = SpatialQueryNode(static_cast<IKDNode *>(br->left), result, mask, center, radius2);
            if (d2 <= radius2)
            {
                queryBranchesVisited++;
                node = static_cast<IKDNode *>(br->right);
                RoomMask *farMask = static_cast<RoomMask *volatile &>(roomMask);
                r += SpatialQueryNode(node, result, farMask, center, radius2);
            }
        }
        else
        {
            r = SpatialQueryNode(static_cast<IKDNode *>(br->right), result, mask, center, radius2);
            if (d2 <= radius2)
            {
                queryBranchesVisited++;
                node = static_cast<IKDNode *>(br->left);
                RoomMask *farMask = static_cast<RoomMask *volatile &>(roomMask);
                r += SpatialQueryNode(node, result, farMask, center, radius2);
            }
        }
        return r;
    }
    queryBranchesCulled++;
    return 0;
}

// FUNCTION: 0x00685D20
KDCreatureBranch *CCArea::BuildCreatureTreeNode(CCArea *self, KDCreatureList *a, KDCreatureList *b, int flag)
{
    KDCreatureList *list = !flag ? b : a;
    if (list->count == 1)
    {
        return (KDCreatureBranch *)list->head;
    }
    if (list->count > 1)
    {
        KDCreatureList L1;
        KDCreatureList L2;
        KDCreatureList L3;
        KDCreatureList L4;
        KDCreatureList L5;
        KDCreatureList L6;
        KDCreatureList::SplitAtMiddle(list, flag, &L1, &L2);
        void *c1;
        void *c2;
        float fv;
        if (flag == 1)
        {
            fv = *(float *)((char *)*(void **)((char *)L1.node + 4) + 0x124);
            KDCreatureList::PartitionAt(b, flag, fv, L1.count, &L3, &L4);
            c1 = BuildCreatureTreeNode(self, &L1, &L3, 0);
            c2 = BuildCreatureTreeNode(self, &L2, &L4, 0);
        }
        else
        {
            fv = *(float *)((char *)*(void **)((char *)L1.node + 4) + 0x120);
            KDCreatureList::PartitionAt(a, flag, fv, L1.count, &L5, &L6);
            c1 = BuildCreatureTreeNode(self, &L5, &L1, 1);
            c2 = BuildCreatureTreeNode(self, &L6, &L2, 1);
        }
        KDCreatureBranch *n = static_cast<KDCreatureBranch *>(self->AllocCreatureTreeNode(CreatureTreeBranch));
        n->Set(c1, c2, flag, fv);
        return n;
    }
    return 0;
}

// FUNCTION: 0x006861F0
CCObject *CCArea::CreateObjectFromTemplate(int type, ResRef *templateRef, const Math::Vector4f *position)
{
    int ok;
    CCObject *r = 0;
    if (type != AreaObjectTypeCreature)
    {
        if (type == AreaObjectTypePlaceable)
        {
            CCPlaceable *p = new CCPlaceable(-1);
            if (p)
            {
                ok = p->InitFromTemplate(templateRef, 0, 0);
                r = reinterpret_cast<CCObject *>(p->AsObject());
            }
        }
    }
    else
    {
        CCCreature *c = new CCCreature(-1, 0, 1);
        if (c)
        {
            {
                WaitForTemplateRimStr(templateRef->ToCString());
            }
            ok = c->LoadTemplateAndFinish(templateRef, 0, 0);
            r = reinterpret_cast<CCObject *>(c->AsObject());
        }
    }
    if (r && ok)
    {
        r->RestoreState();
        float y = position->y, x = position->x;
        float z = GroundHeight((void *)position, 0, 0);
        Math::Vector4f v;
        v.x = x;
        v.y = y;
        v.z = z;
        r->SetLocation(this, &v, 0);
    }
    else if (r)
    {
        delete r;
        r = 0;
    }
    return r;
}

// FUNCTION: 0x006863C0
TeamMap *CCArea::GetTeamMapForType(int object_type)
{
    TeamMap *found = teamMaps.FindValue(object_type);
    if (found != 0)
    {
        return found;
    }
    TeamMap *value = new TeamMap();
    teamMaps.entries.insert(std::pair<const int, TeamMap *>(object_type, value));
    return value;
}

// FUNCTION: 0x00686490
void *__cdecl CCArea::BuildSaveTemplate(void *definition_arg)
{
    Gff4::Template local(0x31455241);
    AddFieldInline(local, Gff4::FieldId::Tag, 0xe);
    AddFieldInline(local, Gff4::FieldId::ObjectID, 4);
    ScriptVariableTable::DefineSaveStruct(&local, definition_arg);
    EffectsHolder::AddEffectListField(&local, definition_arg);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaCreatures,
                   SaveSchema::MakeCRE1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaMinCreatureImportance, 5);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaPlaceables,
                   CCPlaceable::BuildSaveTemplate(definition_arg) | 0xc0000000);
    CCTrigger::RegisterSaveStruct(definition_arg);
    CCTriggerTrap::RegisterSaveStruct(definition_arg);
    CCTriggerAreaTransition::RegisterSaveStruct(definition_arg);
    CCTriggerAudioReverb::RegisterSaveStruct(definition_arg);
    CCTriggerAudioVolume::RegisterSaveStruct(definition_arg);
    CCTriggerAudioMusicVolume::RegisterSaveStruct(definition_arg);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaTriggers, 0xa000ffff);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaAOEs, SaveSchema::MakeAOE1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaWaypoints,
                   (unsigned int)SaveSchema::MakeWPT1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaStores, SaveSchema::MakeSTO1Template(definition_arg) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaSounds, CCSoundObject::SaveTemplate(definition_arg) | 0xc0000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaMap, 0x80000000);
    AddFieldInline(local, Gff4::FieldId::SavegameAreaRoomsViewed, 0x80000005);
    return SaveGame::s_areaTemplate = (void *)((Gff4::RootedFile *)definition_arg)->AddTemplate(&local);
}

// FUNCTION: 0x00686A70
bool CCArea::WalkRoomsForSight(Room *roomp, Room *originRoom, unsigned int targetRoomId)
{
    IRoomLayout *room = reinterpret_cast<IRoomLayout *>(roomp);
    IRoomLayout *origin = reinterpret_cast<IRoomLayout *>(originRoom);
    {
        unsigned int local = room->roomId;
        visitedRoomIds.push_back(local);
    }
    if (origin != room)
    {
        unsigned int id = room->roomId;
        if (!origin->CanSeeRoom(id))
        {
            return false;
        }
    }
    ECBase::ECDynArray<unsigned int> *rooms =
        reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&room->connectivityList);
    for (unsigned k = 0; k < rooms->size(); ++k)
    {
        unsigned int doorRoom = (*rooms)[k];
        if (!visitedRoomIds.VectorContains(doorRoom))
        {
            ECBase::ECDynArray<CCPlaceable *> doors(0);
            unsigned roomId = room->roomId;
            GetDoorsBetweenRooms(roomId, doorRoom, reinterpret_cast<std::vector<void *> *>(&doors));
            bool empty = doors.empty();
            bool open = false;
            for (unsigned int j = 0; j < doors.InlineSize(); ++j)
            {
                if (!doors[j]->DoorBlocks())
                {
                    open = true;
                    break;
                }
            }
            if (open || empty)
            {
                if (doorRoom == targetRoomId)
                {
                    return true;
                }
                Room *next = static_cast<Room *>(GetRoomById(doorRoom));
                if (next != 0)
                {
                    if (WalkRoomsForSight(next, originRoom, targetRoomId))
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00686C10
void CCArea::RebuildCreatureTree()
{
    ResetCreatureTreePools();
    creatureTree = 0;
    unsigned count = creatures.InlineSize();
    unsigned *ids = InlineData(creatures);
    CClientExoApp *app = g_clientExoApp;
    CCParty *party = app->GetParty();
    unk5E8 = count;
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&treeLeavesByY)->Clear(false);
    reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&treeLeavesByX)->Clear(false);
    for (unsigned i = 0; i < count; ++i)
    {
        CCCreature *c = app->GetCreatureById(ids[i]);
        if (c && c->room)
        {
            KDCreatureNode *n = static_cast<KDCreatureNode *>(AllocCreatureTreeNode(CreatureTreeLeaf));
            n->SetCreature(c, (int)party);
            reinterpret_cast<std::vector<unsigned int> *>(&treeLeavesByY)->push_back((unsigned int)n);
            reinterpret_cast<std::vector<unsigned int> *>(&treeLeavesByX)->push_back((unsigned int)n);
        }
    }
    SortCreatureNodes(treeLeavesByX, CompareByX());
    SortCreatureNodes(treeLeavesByY, CompareByY());
    if (treeLeavesByY.InlineSize())
    {
        KDCreatureNode **px = InlineData(treeLeavesByX);
        KDCreatureNode::LinkSorted(px, treeLeavesByX.InlineSize(), 1);
        KDCreatureNode **py = InlineData(treeLeavesByY);
        KDCreatureNode::LinkSorted(py, treeLeavesByY.InlineSize(), 0);
        KDCreatureList y;
        y.head = *InlineGetOrDefault(treeLeavesByY, 0);
        y.node = *InlineGetOrDefault(treeLeavesByY, treeLeavesByY.InlineSize() - 1);
        unsigned ny = treeLeavesByY.InlineSize();
        y.count = ny;
        KDCreatureList x;
        x.head = *InlineGetOrDefault(treeLeavesByX, 0);
        x.node = *InlineGetOrDefault(treeLeavesByX, treeLeavesByX.InlineSize() - 1);
        unsigned nx = treeLeavesByX.InlineSize();
        x.count = nx;
        creatureTree = BuildCreatureTreeNode(this, &y, &x, 0);
    }
}

// FUNCTION: 0x00687360
void CCArea::AddPooledObject(const ECBase::ECString &templateName, unsigned int id)
{
    if (!templateName.empty())
    {
        if (!(unsigned char)creaturePools.map.count(templateName))
        {
            InsertPool(creaturePools, templateName, NewPool());
        }
        ECBase::ECDynArray<unsigned int> *ids = *creaturePools.FindOrDefault(templateName);
        if (ids != 0)
            ids->FindOrAppend(id);
    }
}

// FUNCTION: 0x00687410
bool CCArea::CreatePool(ResRef *name, unsigned int size)
{
    if (g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING && size != 0 && size <= 50)
    {
        ECBase::ECString key;
        name->ToString(&key);
        CreaturePoolMap &pools = creaturePools;
        if (static_cast<unsigned char>(pools.map.count(key)) == 0)
        {
            ECBase::ECDynArray<unsigned int> *pool = new ECBase::ECDynArray<unsigned int>(size);
            PutPool(pools, key, pool);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00687830
void *CCArea::CreateObject(int type, ResRef *templateRef, const Math::Vector4f *position)
{
    unsigned int i = 0;
    const Math::Vector4f *pos = position;
    ECBase::ECString name;
    void *result = 0;
    templateRef->ToString(&name);
    ECBase::ECDynArray<unsigned int> *vec = *creaturePools.FindOrDefault(name);
    if (vec != 0)
    {
        i = 0;
        if (i < vec->size())
        {
            do
            {
                unsigned int *p;
                if (i < vec->InlineSize())
                {
                    p = &vec->CheckedAt(i);
                }
                else
                    p = &ECBase::ECDynArray<unsigned int>::s_default;
                CCCreature *c = g_clientExoApp->GetCreatureById(*p);
                if (c != 0 && reinterpret_cast<CreaturePoolRef *>(&c->creaturePoolRef)->GetAvailable() != 0)
                {
                    reinterpret_cast<CreaturePoolRef *>(&c->creaturePoolRef)->SetAvailable(0);
                    c->ResetPooledCreature();
                    c->SetPosition(pos, false);
                    result = c;
                    break;
                }
                i = i + 1;
            } while (i < vec->size());
        }
    }
    else
    {
        result = CreateObjectFromTemplate(type, templateRef, pos);
    }
    return result;
}

// FUNCTION: 0x00687980
void CCArea::AddObjectToTeam(CGameObject *object, int team)
{
    if (team != -1)
    {
        int type = object->objectType;
        TeamMap *map = GetTeamMapForType(type);
        ECBase::ECDynArray<void *> *list = map->FindValue(team);
        if (list == 0)
        {
            list = new ECBase::ECDynArray<void *>(0);
            map->entries.insert(std::pair<const int, ECBase::ECDynArray<void *> *>(team, list));
        }
        team = object->CGameObject_data.Get();
        list->push_back((void *)team);
    }
}

// FUNCTION: 0x00687A50
void CCArea::RemoveObjectFromTeam(CGameObject *object, int team)
{
    if (team != -1)
    {
        int type = object->objectType;
        TeamMap *map = GetTeamMapForType(type);
        ECBase::ECDynArray<void *> *members = map->FindValue(team);
        if (members != 0)
        {
            void *id = (void *)object->CGameObject_data.Get();
            members->RemoveValue(id);
            if (members->empty())
            {
                ((Core::AreaVectorOps *)map)->MapEraseDeleteVector<int, ECBase::ECDynArray<void *> *>(team);
            }
        }
    }
}

#include "CCTrigger.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"

// Loads one trigger (from the save struct when gff is 0, else from the area
// GFF struct), places it in the area and records its id in the area's reverb,
// volume and trap lists.
static __forceinline void LoadTrigger(CCArea *area, CCTrigger *trigger, CResGFF *gff, unsigned int *handle,
                                      Gff4::BlockRef *record, unsigned int &id)
{
    if (!trigger->Load(gff, handle, reinterpret_cast<int>(record)))
    {
        delete trigger;
        return;
    }
    trigger->SetLocation(area, &trigger->position, 0);
    if (trigger->AsTriggerAudioReverb())
    {
        id = trigger->CGameObject_data.Get();
        area->reverbTriggerIds.push_back(id);
    }
    if (trigger->AsTriggerAudioVolume())
    {
        id = trigger->CGameObject_data.Get();
        area->volumeTriggerIds.push_back(id);
    }
    if (trigger->AsTriggerTrap())
    {
        id = trigger->CGameObject_data.Get();
        area->trapIds.push_back(id);
    }
}

// FUNCTION: 0x00687AC0
int CCArea::ReadTriggerList(void *areStruct, void *saveStructPtr)
{
    unsigned int id;
    char list[20];
    Gff4::BlockRef genericList(0, 0, 0);
    Gff4::BlockRef structList(0, 0, 0);
    Gff4::BlockRef empty(0, 0, 0);
    Gff4::BlockRef *save = static_cast<Gff4::BlockRef *>(saveStructPtr);
    if (save->block)
    {
        Gff4::BlockRef current;
        genericList = *save->GetGenericListField(&current, Gff4::FieldId::SavegameAreaTriggers);
        structList = *save->GetStructListField(&current, Gff4::FieldId::SavegameAreaTriggers);
        Gff4::RefOut generic;
        Gff4::BlockRef record(0, 0, 0);
        unsigned int count = 0;
        if (genericList.block)
            count = genericList.GetListCount();
        else if (structList.block)
            count = structList.GetListCount();

        unsigned int index = 0;
        if (index < count)
        {
            unsigned int type = 0;
            do
            {
                if (genericList.block)
                {
                    generic = genericList.GetGenericListElement(index);
                    if (generic.block)
                    {
                        Gff4::Handle resolved;
                        Gff4::Handle *value = reinterpret_cast<Gff4::BlockRef &>(generic).ResolveStruct(&resolved);
                        record.block = value->block;
                        record.blockOffset = value->blockOffset;
                        record.offset = value->typeWord.value;
                    }
                }
                else
                {
                    Gff4::BlockRef element;
                    record = *static_cast<Gff4::BlockRef *>(structList.GetStructListElement(&element, index));
                }
                current = record;
                CCTrigger *trigger = static_cast<CCTrigger *>(
                    CCTrigger::Create(current.GetRawDword(Gff4::FieldId::SavegameAreaTriggerType, type)));
                if (trigger)
                    LoadTrigger(this, trigger, 0, 0, &record, id);
                ++index;
            } while (index < count);
        }
    }
    else
    {
        unsigned int handle;
        if (GetList(list, static_cast<unsigned int *>(areStruct), "TriggerList"))
        {
            for (unsigned int index = 0; index < GetListCount(list); ++index)
            {
                if (GetListElement(&handle, list, index) && GetStructType(&handle) == 1)
                {
                    int success;
                    int type = static_cast<CResGFF *>(this)->ReadFieldINT(&handle, "Type", &success, 0);
                    CCTrigger *trigger = static_cast<CCTrigger *>(CCTrigger::Create(type));
                    if (trigger)
                        LoadTrigger(this, trigger, static_cast<CResGFF *>(this), &handle, &empty, id);
                }
            }
        }
    }
    RebuildReverbPresetList();
    return 1;
}

// FUNCTION: 0x00687EC0
bool CCArea::RoomsConnectedForSight(IRoomLayout *visitor, unsigned int roomId)
{
    IRoomLayout *room = static_cast<IRoomLayout *>(GetRoomById(roomId));
    if (room != 0)
    {
        if (reinterpret_cast<std::vector<void *> *>(&room->connectivityList)->empty())
        {
            if (visitor->CanSeeRoom(roomId))
            {
                return true;
            }
        }
    }
    visitedRoomIds.FUN_005198D0(false);
    return WalkRoomsForSight(reinterpret_cast<Room *>(visitor), reinterpret_cast<Room *>(visitor), roomId);
}

// FUNCTION: 0x006880E0
void CCArea::SetCurrent(bool current)
{
    if (current)
    {
        if (isCurrent != current)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
            {
                party->inventoryFullTelemetrySent = 0;
            }
        }
    }
    isCurrent = current;
    for (unsigned int i = 0; i < objectIds.InlineSize(); ++i)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(objectIds[i]);
        if (obj != 0)
        {
            obj->RequestAILevelUpdate(current);
        }
    }
    if (current)
    {
        if (exploredMap != 0)
        {
            exploredMap->MakeCurrent();
            CCCreature *c = g_clientExoApp->GetControlledCreature();
            if (c != 0)
            {
                exploredMap->MarkPosition(&c->position.x);
            }
        }
        SoundManager::Get()->SetReverbPresets(&reverbPresets);
        ApplyReverbPreset(0.0f);
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            party->UpdatePortraitsForArea();
        }
        int height;
        ECBase::ECString *name = minimapAttribute.GetValueAddress();
        {
            minimapTexture = TexManager::TextureManager::Get()->Load(*name, 1, 0);
        }
        int width = TexManager::GetTextureWidth(*name);
        height = TexManager::GetTextureHeight(*name);
        mapPixelsX = reinterpret_cast<Stub *>(&minimapWidth)->GetFloat_0xC() * (float)width;
        mapPixelsY = reinterpret_cast<Stub *>(&minimapHeight)->GetFloat_0xC() * (float)height;
        return;
    }
    minimapTexture = (Graphics::Texture *)0;
}

// FUNCTION: 0x006882C0
void CCArea::ReadFromSave(unsigned int *areStruct, Gff4::BlockRef *save)
{
    unsigned int elem;
    unsigned int saveStruct;
    struct
    {
        unsigned int handle;
        char label[16];
    } list;

    ScriptVariableTable *vt = &variableTable;
    if (vt != 0)
    {
        vt->ReadFromGff3(this, (unsigned int)areStruct, 1, false);
        vt->ReadFromSave(save, 0, true);
        unsigned int key[2] = {0, 2};
        areaId = vt->ForScript_GetLocalInt((const ScriptVariableKey *)key);
    }

    CResGFF::GetStruct((int *)&saveStruct, areStruct, "EventScripts");
    CResGFF::GetList(&list, &saveStruct, "EnabledEvents");

    int success;
    for (int index = 0; index < (int)CResGFF::GetListCount(&list); ++index)
    {
        std::set<int> *tree = &disabledEvents;
        CResGFF::GetListElement(&elem, &list.handle, index);
        int eventId = CResGFF::ReadFieldINT(&elem, "EventId", &success, 0);
        std::set<int>::iterator hint = tree->end();
        --hint;
        tree->insert(hint, eventId);
    }

    CResGFF::GetList(&list, &saveStruct, "EventListeners");
    for (int idx = 0; idx < (int)CResGFF::GetListCount(&list); ++idx)
    {
        std::vector<EventListener *> *listeners = reinterpret_cast<std::vector<EventListener *> *>(&eventListeners);
        CResGFF::GetListElement(&elem, &list.handle, idx);
        EventListener *listener = new EventListener();
        listener->ReadFromGff3(this, &elem);
        listeners->push_back(listener);
    }

    Gff4::BlockRef *saveStructPtr = save;
    ReadWaypointList(areStruct, saveStructPtr);

    GameModeLoading *mode =
        static_cast<GameModeLoading *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_LOADING]);
    if (tag == mode->arrivalPoint.areaTag)
    {
        unsigned tagLength = mode->arrivalPoint.waypointTag.size();
        Math::Vector4f pos;
        Math::Vector4f orient;
        pos.x = mode->arrivalPoint.position.x;
        pos.y = mode->arrivalPoint.position.y;
        pos.z = mode->arrivalPoint.position.z;
        orient.x = mode->arrivalPoint.facing.x;
        orient.y = mode->arrivalPoint.facing.y;
        orient.z = mode->arrivalPoint.facing.z;
        if (tagLength != 0)
        {
            int wpId = g_clientExoApp->GetModule()->GetWaypointIdByTag(&mode->arrivalPoint.waypointTag);
            CCWayPoint *wp = static_cast<CCWayPoint *>(g_clientExoApp->GetWayPointById(wpId));
            if (wp != 0)
            {
                pos.v = wp->position.v;
                orient.v = wp->orientation.v;
            }
        }
        if (!static_cast<GameModeLoadingState *>(g_clientExoApp->GetLoadingData())->loadedFromSave)
        {
            CCCreature *obj = g_clientExoApp->GetControlledCreature();
            if (obj != 0)
            {
                obj->SetPosition(&pos, false);
                obj->SetOrientation(&orient.v);
            }
        }
        CameraControllerBase *cam = g_clientExoApp->gameModeController->cameraController;
        cam->SetTarget(g_clientExoApp->GetControlledCreatureId());
        cam->resetPending = 1;
        cam->SyncZoomToScene();
        cam->Update(65505.0f);
        mode->cameraRig->Update(65505.0f);
        saveStructPtr = save;
    }

    ReadPlaceableList(areStruct, saveStructPtr);
    ReadTriggerList(areStruct, saveStructPtr);
    ReadCreatureList(areStruct, saveStructPtr);
    ReadSoundList(areStruct, saveStructPtr);
    ReadStoreList(areStruct, saveStructPtr);
    ReadAreaEffectList(areStruct, saveStructPtr);
    SEffectsHolder::ReadFromSave(0, 0, saveStructPtr);
}

// FUNCTION: 0x006886F0
void CCArea::RoomsSeen(ECBase::ECDynArray<int> *param_1)
{
    static int s_roomsSeenDisabled;
    CCArea *self = this;
    if (self->GetRoomCount() != 0 && !s_roomsSeenDisabled)
    {
        self->roomsSeenDirty = 0;
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> found(i);
        if (param_1->size() > 0)
        {
            do
            {
                IRoomLayout *room = static_cast<IRoomLayout *>(self->GetRoomById((*param_1)[i]));
                if (room != 0)
                {
                    unsigned int value = (*param_1)[i];
                    if (found.IndexOf(value) == -1)
                    {
                        found.push_back(value);
                    }
                    ECBase::ECDynArray<unsigned int> *r = &room->visibilityList;
                    unsigned int j = 0;
                    if (r->size() > 0)
                    {
                        do
                        {
                            if (self->RoomsConnectedForSight(room, (*r)[j]))
                            {
                                unsigned int *d = &(*r)[j];
                                if (found.IndexOf(*d) == -1)
                                {
                                    found.push_back(*d);
                                }
                            }
                            j++;
                        } while (j < r->size());
                    }
                }
                i++;
            } while (i < param_1->size());
        }
        unsigned int n = found.InlineSize();
        unsigned int k = 0;
        if (n > 0)
        {
            do
            {
                unsigned int *v = &found[k];
                if (self->roomsViewed.IndexOf(*v) == -1)
                {
                    self->roomsViewed.push_back(*v);
                }
                k++;
            } while (k < n);
        }
        EC::ChunkManager *chunks = self->chunkManager_658;
        if (chunks != 0)
        {
            int idx = 0;
            int count = chunks->GetRoomCount();
            if (count > 0)
            {
                do
                {
                    IRoomLayout *room = chunks->GetRoomAtIndex(idx);
                    if (room != 0)
                    {
                        unsigned int id = room->roomId;
                        if (found.VectorContains(id))
                        {
                            room->SetSeen(1, 0);
                            room->Show(1);
                        }
                        else
                        {
                            id = room->roomId;
                            if (self->roomsViewed.VectorContains(id))
                            {
                                room->SetSeen(2, 0);
                                room->Show(1);
                            }
                            else
                            {
                                room->SetSeen(0, 0);
                                room->Show(0);
                            }
                        }
                    }
                    idx++;
                    count = chunks->GetRoomCount();
                } while (idx < count);
            }
        }
    }
}

// FUNCTION: 0x00688CB0
CCArea::CCArea(CResRef resref, int unused, unsigned id)
    : CGameObject(4, id), CResARE(static_cast<ResRef *>(resref)), SEffectsHolder(), SmartData::SmartObject(),
      reverbStack(0), creaturePools(0), resRefAttribute(ECBase::ECString()), nameAttribute(ECBase::ECString()),
      minimapAttribute(ECBase::ECString()), northAttribute(0), minimapBottom(0.0f), minimapLeft(0.0f), minimapTop(0.0f),
      minimapRight(0.0f), minimapWidth(0.0f), minimapHeight(0.0f), minimapTexture(0), triggerAndAreaOfEffectIds(0),
      waitingPlaceables(0), waitingCreatures(0), trapIds(0), reverbTriggerIds(0), volumeTriggerIds(0),
      soundsRegionsAtListener(0), eventListeners(0), soundObjectIds(0), reverbPresets(0), roomsViewed(0),
      visitedRoomIds(0), treeLeavesByY(0), treeLeavesByX(0), queryResult(0), ownedObjects(0), lastPartyRooms(0),
      partyRooms(0), staticObjectIds(0), creatures(0), objectIds(0), stages(0), pooledVfx(0),
      doorsBetweenRooms(ECBase::ECDynArray<unsigned int>(0))
{
    idInfo = ::operator new(12);
    flags = 0;
    unk668 = 0;
    unk664 = 0;
    unk22C = 0;
    unk380 = 0;
    updateActive = 1;
    isCurrent = 0;
    unk384 = 0;
    unk388 = 0;
    unk3E8 = 0;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), (GameObject *)this));
    unk3F4 = 0;
    unk230 = 0;
    loadedFromSave = 0;
    loadScreenId = 0;
    importanceFilter = -1;
    northAttribute.Set(0);
    currentEvent = 0;
    redirectedEvent = 0;
    unk3F8 = 0;
    creatureTree = 0;
    objectTimer = new ObjectTimer;
    sceneActive = 0;
    exploredMap = 0;
    areaId = 0;
    scene = EclipseGame::Get()->CreateScene(false, false);
    if (scene)
    {
        scene->SetPhysicsSimulationEnabled(true);
        physicsTriggerReport = new CPhysicsTriggerReport;
        Physics::IPhysicsScene *physics = (Physics::IPhysicsScene *)scene->GetPhysicsScene(0);
        physics->SetTriggerReport((int)physicsTriggerReport);
        ECBase::ECString text;
        static_cast<ResRef *>(resref)->ToString(&text);
        scene->SetName(text.c_str());
    }
    roomsSeenDirty = 1;
    ((Core::AreaVectorOps *)&lastPartyRooms)->VectorReserveIfLarger<unsigned>(4);
    ((Core::AreaVectorOps *)&partyRooms)->VectorReserveIfLarger<unsigned>(4);
    frameEffects = new Renderer::FrameBufferEffects(3);
    RegisterAreaAttribute(this, L"ResRef", &resRefAttribute);
    RegisterAreaAttribute(this, L"Name", &nameAttribute);
    RegisterAreaAttribute(this, L"Minimap", &minimapAttribute);
    RegisterAreaAttribute(this, L"North", &northAttribute);
    RegisterAreaAttribute(this, L"MinimapBottom", &minimapBottom);
    RegisterAreaAttribute(this, L"MinimapLeft", &minimapLeft);
    RegisterAreaAttribute(this, L"MinimapTop", &minimapTop);
    RegisterAreaAttribute(this, L"MinimapRight", &minimapRight);
    RegisterAreaAttribute(this, L"MinimapWidth", &minimapWidth);
    RegisterAreaAttribute(this, L"MinimapHeight", &minimapHeight);
    chunkManager_658 = new EC::ChunkManager;
    flags = 0;
    unk668 = 0;
    unk664 = 0;
    noRest = 0;
    effectList = new EffectList;
    ResetCreatureTreePools();
    reverbTriggersNow = new std::vector<unsigned int>(0);
    reverbTriggersBefore = new std::vector<unsigned int>(0);
    unk6D4 = 0;
    colorCurveName.Assign(L"");
    {
        ECBase::ECString messageName(L"OnMinimapScaleChangedMessage");
        MessageFactoryRegistry::Get()->RegisterText<OnMinimapScaleChangedMessage>(messageName);
    }
}

// FUNCTION: 0x00689A80
unsigned int CCArea::Get()
{
    return CGameObject_data.Get();
}

// FUNCTION: 0x006898C0
Messages::ClassInfo *CCArea::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006898D0
unsigned char CCArea::GetObjectType()
{
    unsigned int result = objectType;
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x006898F0
void *CCArea::AsEffectsHolder()
{
    return static_cast<SEffectsHolder *>(this);
}

// The original calls StaticClassInfo (0x0067A5E0) from another file: it reloads
// ecx after the call, which a body in this file would let the compiler skip.
// Declared here without its body until the file is split.
namespace Registration
{
class CCArea : public ::CCArea
{
  public:
    static Messages::ClassInfo *GetClassInfo();
};
} // namespace Registration

#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00689BF0
int CCArea::RegisterClass()
{
    if (Registration::CCArea::GetClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCArea::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// FUNCTION: 0x0068AF30
int CCArea::Update(int unused)
{
    GameModeController *gm = g_clientExoApp->gameModeController;
    if (gm != 0)
    {
        scene->SetCutoff(gm->roofFadeValueCopy, gm->roofFadeFlag);
        gm->roofFadeFlag = 0;
    }
    if (updateActive != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            partyRooms.Clear(false);
            party->GatherMemberRooms(&partyRooms, 0);
            if (partyRooms != lastPartyRooms)
            {
                roomsSeenDirty = 1;
                lastPartyRooms = partyRooms;
            }
        }
        if (roomsSeenDirty == 1)
        {
            RoomsSeen(&lastPartyRooms);
        }
    }
    EclipseGame *game = EclipseGame::Get();
    EC::ITimer *timer = game->timerB4;
    float seconds = timer->GetDeltaSeconds();
    if (chunkManager_658 != 0 && chunkManager_658->layoutType == 2)
    {
        int index = 0;
        int count = GetRoomCount();
        if (count > 0)
        {
            do
            {
                IRoomLayout *room = GetRoomByIndex(index);
                if (room != 0)
                {
                    room->UpdateDarkness(seconds);
                }
                index = index + 1;
            } while (index < (int)GetRoomCount());
        }
    }
    UpdateLayout();
    return 1;
}

// FUNCTION: 0x0068B050
int CCArea::RemoveObject(unsigned int param)
{
    CGameObject *obj;
    RemoveFromObjectLists(param);
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    if (arr->GetGameObject(param, (int *)&obj) != DAT_00B59409 || obj == 0)
        return 1;
    CCCreature *p = obj->GetCreature();
    if (obj->AsObject() != 0)
    {
        if (p == 0)
            return 1;
        if (p->IsDead() != 0)
            return 1;
    }
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        if (player->GetControlledCreature() != 0)
        {
            CCCreature *c = player->GetControlledCreature();
            if (c->CGameObject_data.Get() == param)
            {
                if (IsEventTypeEnabled(ScriptConst::EVENT_TYPE_EXIT) == 1)
                {
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_EXIT;
                    ev->creator = obj->CGameObject_data.Get();
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, param, CGameObject_data.Get(), 10, (int)ev);
                }
                SetCurrent(false);
            }
        }
    }
    return 1;
}

#include "CCArea.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "SaveGame.h"
#include "EC/ChunkManager.h"
#include "IAreaLayout.h"
#include "IRoomLayout.h"
#include "Graphics/ISceneInstance.h"
#include "ExploredAreaMap.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "ECResMan/ResMan.h"
#include "Math/Vector4f.h"
#include <math.h>
#include <utility>

extern CClientExoApp *g_clientExoApp;
extern const unsigned int DAT_00AF046C;

typedef std::pair<ECBase::ECString, ECBase::ECString> MinimapLink;

// The original 0x00587F20 body is visible to this caller.
inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3(Math::Vector4f *out,
                                                                                 const void *fieldRef,
                                                                                 const Math::Vector4f &fallback)
{
    if (fieldRef != 0)
    {
        unsigned int imageInfo[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageInfo));
        const Gff4::Field *field = static_cast<const Gff4::Field *>(fieldRef);
        const char *dataBase = reinterpret_cast<const char *>(header) + header->dataBase;
        int offset = dataPtr + field->unk08 - dataBase;
        Gff4::CopyFloatVector3(&out->x, dataBase, offset);
    }
    else
    {
        out->x = fallback.x;
        out->y = fallback.y;
        out->z = fallback.z;
    }
    return out;
}

static __forceinline void ReadMinimapVector(Gff4::StructReader &sr, Math::Vector4f *out, unsigned int id,
                                            const Math::Vector4f &def)
{
    sr.ReadFloatVector3(out, sr.GetTemplateView().FindFieldById(id), def);
}

static __forceinline unsigned char *MapBytes(ECBase::ECDynArray<unsigned char> &arr)
{
    unsigned int len = arr.size();
    if (len != 0)
    {
        unsigned char &front = *arr.begin();
        return &front;
    }
    return 0;
}

static __forceinline IAreaLayout *SceneLayout(Graphics::ISceneInstance *s)
{
    void *rawLayout = s->layout;
    IAreaLayout *areaLayout = static_cast<IAreaLayout *>(rawLayout);
    return areaLayout;
}

static __forceinline SaveGame *CurrentSave()
{
    CClientExoApp *app = g_clientExoApp;
    SaveGame *save = app->saveGame;
    return save;
}

// FUNCTION: 0x0068B1B0
int CCArea::Load()
{
    const char *areaResRef = GetResRef().ToCString();
    ECBase::ECString areaName(areaResRef);
    vf68();

    ECBase::ECString display;
    ECBase::ECString::Format(&display, L"(%u)%ls", CGameObject_data.Get(), areaName.c_str());
    const wchar_t *displayStr = display.c_str();
    vf70(displayStr);

    int isLoaded = loaded;
    if (!isLoaded)
    {
        return 0;
    }

    unsigned int root;
    GetRootStruct(&root);
    ReadAreaFields(&root);
    bool layoutLoaded = LoadLayout(&root);
    if (!layoutLoaded)
    {
        return 0;
    }

    Gff4::BlockRef save;
    save.block = 0;
    save.blockOffset = 0;
    save.offset = 0;
    if (CurrentSave() != 0)
    {
        Gff4::BlockRef tmp = CurrentSave()->GetAreaStruct(areaName, false);
        if (tmp.block != 0)
        {
            unsigned int def = 0;
            unsigned int rawObjId = tmp.GetRawDword(Gff4::FieldId::ObjectID, &def);
            if (rawObjId != 0xFFFFFFFF)
            {
                save = tmp;
                loadedFromSave = 1;
            }
        }
    }

    ReadFromSave(&root, &save);

    unsigned int cap = creatures.Count();
    cap += 5;
    nodePools[0].ReserveIfAboveSize(cap);
    nodePools[1].ReserveIfAboveSize(cap);

    int slotObjId = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tag, slotObjId);

    int h = unk668;
    int w = unk664;
    float cells = (float)((w * h) * 0.125);
    float c = (float)ceil((double)cells);
    unsigned char n = (unsigned char)(int)c;
    unk22C = n;
    vf64();

    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        cm->Initialize(scene);
        for (int i = 0; i < cm->GetRoomCount(); ++i)
        {
            IRoomLayout *room = cm->GetRoomAtIndex(i);
            if (room != 0)
            {
                room->SetSeen(0, 0);
            }
        }

        if (save.block != 0 && save.HasField(Gff4::FieldId::SavegameAreaRoomsViewed))
        {
            Gff4::BlockRef listRef;
            save.GetStructFieldRef(&listRef, Gff4::FieldId::SavegameAreaRoomsViewed);
            if (listRef.block != 0)
            {
                unsigned int count = listRef.GetListCount();
                for (unsigned int i = 0; i < count; ++i)
                {
                    int rid = listRef.GetListElementDword(i);
                    roomsViewed.FindOrAppend((unsigned int)rid);
                    IRoomLayout *room = static_cast<IRoomLayout *>(cm->FindRoomById(rid));
                    if (room != 0)
                    {
                        room->SetSeen(2, 0);
                    }
                }
            }
        }

        unsigned int roomCount = cm->GetRoomCount();
        visitedRoomIds.ReserveIfAboveSize(roomCount);
        Resources areaRes(cm->res420);
        ApplyAreaDataGrade(&areaRes);
    }

    minimapBottom.Set(0.0f);
    minimapLeft.Set(0.0f);
    minimapTop.Set(0.0f);
    minimapRight.Set(0.0f);
    minimapWidth.Set(1.0f);
    minimapHeight.Set(1.0f);

    Resources mmi = Resources::Find(layoutName + L"_mmi.gff", DAT_00AF046C);
    if (mmi.resource != 0)
    {
        unsigned int sz = mmi.Size();
        void *data = mmi.Data();
        Gff4::ImageView img(data, sz);

        Math::Vector4f vMin;
        ReadMinimapVector(img.GetRootStructReader(), &vMin, Gff4::FieldId::EnvMinimapLowerLeftPoint,
                          Math::Vector4f(0.0f, 0.0f, 0.0f));
        {
            Math::Vector4f vMax;
            ReadMinimapVector(img.GetRootStructReader(), &vMax, Gff4::FieldId::EnvMinimapUpperRightPoint,
                              Math::Vector4f(0.0f, 0.0f, 0.0f));
            {
                Math::Vector4f vSize;
                ReadMinimapVector(img.GetRootStructReader(), &vSize, Gff4::FieldId::EnvMinimapTextureMapCoords,
                                  Math::Vector4f(1.0f, 1.0f, 1.0f));
                minimapBottom.Set(vMin.y);
                minimapLeft.Set(vMin.x);
                minimapTop.Set(vMax.y);
                minimapRight.Set(vMax.x);
                minimapWidth.Set(vSize.x);
                minimapHeight.Set(vSize.y);
            }
        }
        minimapAttribute.Set(layoutName.ToLowerAscii() + L"_mmap_ph");
        if (!ECResMan::Manager()->HasResource(*minimapAttribute.GetValueAddress() + L".dds"))
        {
            minimapAttribute.Set(layoutName.ToLowerAscii() + L"_mmap");
        }
    }
    else
    {
        const Math::Vector4f &lo = SceneLayout(scene)->v50;
        IAreaLayout *layout = static_cast<IAreaLayout *>(scene->layout);
        float bottom = lo.y;
        minimapBottom.Set(bottom);
        float left = lo.x;
        minimapLeft.Set(left);
        float top = layout->v60.y;
        minimapTop.Set(top);
        float right = layout->v60.x;
        minimapRight.Set(right);
        const char *resRefStr = ref68.ToCString();
        resRefAttribute.Set(resRefStr);
        const char *minimapRefStr = ref68.ToCString();
        minimapAttribute.Set(L"minimap_" + ECBase::ECString(minimapRefStr).Left(6));
    }

    ExploredAreaMap *map = new ExploredAreaMap();
    exploredMap = map;
    map->Init(minimapLeft.Get(), minimapTop.Get(), minimapRight.Get(), minimapBottom.Get());

    ECBase::ECDynArray<unsigned char> savedMap = ReadSavedAreaMap(save);
    unsigned int byteCount = savedMap.size();
    if (byteCount != 0)
    {
        unsigned int savedSize = savedMap.size();
        exploredMap->SetBits(MapBytes(savedMap), savedSize);
    }

    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0)
    {
        ECBase::ECDynArray<MinimapLink> links = g_clientExoApp->GetModule()->GetLinkAreaMiniMaps();
        for (unsigned int linkIdx = 0; linkIdx < links.InlineSize(); ++linkIdx)
        {
            ECBase::ECString other(L"");
            bool matchesFirst = links[linkIdx].first.EqualsNoCase(&areaName);
            if (matchesFirst)
            {
                other = links[linkIdx].second;
            }
            else if (links[linkIdx].second.EqualsNoCase(&areaName))
            {
                MinimapLink *linkPair = static_cast<MinimapLink *>(links.At(linkIdx));
                other = linkPair->first;
            }
            else
            {
                continue;
            }

            if (CurrentSave() != 0)
            {
                ECBase::ECDynArray<unsigned char> otherMap =
                    ReadSavedAreaMap(CurrentSave()->GetAreaStruct(other, false));
                unsigned int byteCount = otherMap.size();
                if (byteCount != 0)
                {
                    unsigned int otherSize = otherMap.size();
                    exploredMap->OrBits(MapBytes(otherMap), otherSize);
                }
            }
        }
    }

    RegisterClass();
    unk6D4 = 0;
    return 1;
}

// FUNCTION: 0x0068BF90
int CCArea::AddObject(unsigned int id, int flag)
{
    CGameObject *obj;
    CGameObjectArray *array = g_clientExoApp->objectArray;
    unsigned int objectId = id;
    if (array->GetGameObject(objectId, (int *)&obj) != DAT_00B59409)
    {
        return 0;
    }
    if (objectIds.VectorContains(id))
    {
        RemoveObject(objectId);
    }
    AddToObjectLists(objectId);
    if (obj->GetCreature() != 0)
    {
        CCPlayer *player = g_clientExoApp->player;
        if (player != 0 && player->GetControlledCreature() != 0)
        {
            CCCreature *cr = player->GetControlledCreature();
            if (cr->CGameObject_data.Get() == objectId)
            {
                if (flag == 1 && IsEventTypeEnabled(ScriptConst::EVENT_TYPE_ENTER) == 1)
                {
                    CScriptEvent *ev = new CScriptEvent;
                    ev->type = ScriptConst::EVENT_TYPE_ENTER;
                    ev->creator = objectId;
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, objectId, CGameObject_data.Get(), 10, (int)ev);
                }
                SetCurrent(true);
            }
        }
    }
    CRoom *r = (CRoom *)RoomAt((char *)obj->AsObject() + 0x120);
    if (r != 0)
    {
        ((CCObject *)obj->AsObject())->SetRoom(r);
    }
    return 1;
}

// FUNCTION: 0x0068C190
void CCArea::RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA, unsigned int roomB)
{
    unsigned int lo;
    unsigned int hi;
    if (roomA <= roomB)
    {
        lo = roomA;
        hi = roomB;
    }
    else
    {
        lo = roomB;
        hi = roomA;
    }
    RoomDoorKey key = {lo, hi};
    ECBase::ECDynArray<unsigned int> &v = doorsBetweenRooms.entries[key];
    v.push_back(doorId);
    roomsSeenDirty = 1;
}

// FUNCTION: 0x0068CA40
CCArea *CCArea::Clone()
{
    return new CCArea(*this);
}

// FUNCTION: 0x0068CAC0 CCArea::Clone

// FUNCTION: 0x00707020
void CCArea::RestorePreviousActive()
{
    sceneActive = 0;
    CCArea *prev = *reinterpret_cast<CCArea **>(reinterpret_cast<char *>(this) + 0x6E8);
    if (prev != 0)
    {
        prev->SetSceneActive(true);
    }
}

// FUNCTION: 0x00707040
void CCArea::ActivateSavingPrevious()
{
    *reinterpret_cast<CCArea **>(reinterpret_cast<char *>(this) + 0x6E8) = g_clientExoApp->GetControlledCreatureArea();
    SetSceneActive(true);
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    sceneActive = 1;
    void *object = (void *)RoomAt(&p);
    SetFocusObject(object);
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        int index = 0;
        unsigned int count = cm->GetRoomCount();
        if ((int)count > 0)
        {
            do
            {
                IRoomLayout *room = cm->GetRoomAtIndex(index);
                if (room != 0)
                {
                    room->SetSeen(1, 0);
                }
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < (int)count);
        }
    }
}

namespace
{
__forceinline PooledVfx &PooledVfxEntry(std::vector<PooledVfx> &pool, unsigned index)
{
    if (index < pool.size())
        return pool[index];
    return CCArea::s_emptyPooledVfx;
}

struct ScopedPooledVfxParams : VisualEffectParams
{
    __forceinline ScopedPooledVfxParams()
    {
        scale = 1.0f;
        tint = 0;
    }
    __forceinline ~ScopedPooledVfxParams()
    {
        ReleaseTint();
    }
};
} // namespace

// FUNCTION: 0x00685E50
unsigned int CCArea::PlacePooledVfx(unsigned int owner, void *position, void *orientation)
{
    const Math::Vector4f *pos = static_cast<const Math::Vector4f *>(position);
    const Math::Vector4f *dir = static_cast<const Math::Vector4f *>(orientation);
    for (unsigned i = 0; i < pooledVfx.size(); ++i)
    {
        if (PooledVfxEntry(pooledVfx, i).free)
        {
            PooledVfxEntry(pooledVfx, i).free = false;
            PooledVfxEntry(pooledVfx, i).key = owner;
            unsigned handle = PooledVfxEntry(pooledVfx, i).handle;
            CCVisualEffect *effect = VfxManager::Get()->Find(handle);
            if (effect)
            {
                effect->CCObject::SetPosition(pos, false);
                effect->SetOrientation(static_cast<const __m128 *>(orientation));
                effect->SetShownInRoom(true);
            }
            return handle;
        }
    }

    ScopedPooledVfxParams params;
    params.f0 = 30000;
    params.owner = CGameObject_data.Get();
    unsigned handle = VfxManager::Get()->Place(&params, -1, 2, pos, dir, 0);
    PooledVfx entry;
    entry.handle = handle;
    entry.key = owner;
    CCVisualEffect *effect = VfxManager::Get()->Find(handle);
    if (effect)
        effect->SetShownInRoom(true);
    entry.free = false;
    pooledVfx.push_back(entry);
    return handle;
}

// FUNCTION: 0x00684760
void CCArea::DestroyContents()
{
    SetSceneActive(false);

    ClientAIMaster *aiMaster = g_clientExoApp->clientAIMaster;
    int count = static_cast<int>(soundObjectIds.InlineSize());
    for (int i = 0; i < count; ++i)
    {
        CCSoundObject *sound = g_clientExoApp->GetSoundObjectById(soundObjectIds[i]);
        if (sound != 0)
        {
            aiMaster->UnregisterObject(sound);
            delete sound;
        }
    }
    soundObjectIds.FUN_005198D0(false);

    DestroyOwnedObjects();
    VfxManager::Get()->DestroyAllEffects();
    g_clientExoApp->projectileManager->ClearProjectiles();
    DeleteListedObjects();
    DestroyAllMobileObjects();
    UnregisterFromWorld();

    AIEventList *events = reinterpret_cast<AIEventList *>(&expansions);
    int empty;
    if (!events->IsEmpty())
    {
        do
        {
            ExpansionEntry *entry = static_cast<ExpansionEntry *>(events->PopFront());
            delete entry;
            empty = events->IsEmpty();
        } while (empty == 0);
    }

    void *areaInfo = idInfo;
    if (areaInfo)
    {
        ::operator delete(areaInfo);
        idInfo = 0;
    }

    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        module->RemoveNamedSlot(&tag, CGameObject_data.Get());
    }

    if (g_clientExoApp->GetModule() != 0 && !g_clientExoApp->GetModule()->unk174)
    {
        ECBase::ECString rimName = layoutName + L".rim";
        ECResMan::Manager()->ReleaseRim(rimName);
    }

    chunkManager_658->Unload();
    nodePools[0].DeleteAllVirtual(0);
    nodePools[1].DeleteAllVirtual(0);
    ResetCreatureTreePools();

    if (SoundManager::Get()->music != 0)
    {
        SoundManager *soundManager = SoundManager::Get();
        soundManager->music->SetIntensity(0.0f, 0.0f);
    }
}

template <> inline __declspec(noinline) void ECBase::ECDynArray<float>::InsertAt(const float &value, unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

inline __declspec(noinline) float __cdecl Vector3::Dot3(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}

// FUNCTION: 0x006849C0
ECBase::ECDynArray<unsigned int> CCArea::GetNearestObjects(CCObject *source, int typeMask, int count,
                                                           ECBase::ECString *tag, int group, int hostility, int living,
                                                           int perceived, int includeSource)
{
    ECBase::ECDynArray<unsigned int> result(0);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    int center = 0;
    ECBase::ECDynArray<float> distances(0);
    ECBase::ECDynArray<unsigned int> *ids = &objectIds;
    CCObject *object;
    if (source && source->AsObject())
    {
        unsigned int sourceId = source->CGameObject_data.Get();
        __m128 origin = source->position.v;
        for (; center < static_cast<int>(ids->size()); ++center)
        {
            if ((*ids)[center] == sourceId)
                break;
        }
        if (center < static_cast<int>(ids->InlineSize()) && *static_cast<unsigned int *>(ids->At(center)) == sourceId)
        {
            if (includeSource &&
                ObjectPassesSearchFilter(source, typeMask, tag, group, source, hostility, living, perceived))
            {
                distances.InsertAt(0.0f, 0);
                result.InsertAt(source->CGameObject_data.Get(), 0);
            }

            int offset = 1;
            int upperDone = 0, lowerDone = 0;
            while (!upperDone || !lowerDone)
            {
                int index = center + offset;
                if (index < 0)
                {
                    lowerDone = 1;
                    offset = abs(offset);
                    continue;
                }
                if (index >= static_cast<int>(objectIds.size()))
                {
                    upperDone = 1;
                    offset = -abs(offset);
                    continue;
                }
                const unsigned int id = objectIds[index];
                const unsigned int key = id;
                if (!result.VectorContains(key))
                {
                    if (objects->GetGameObject(id, reinterpret_cast<int *>(&object)) == DAT_00B59409 &&
                        ObjectPassesSearchFilter(object, typeMask, tag, group, source, hostility, living, perceived))
                    {
                        Math::Vector4f delta;
                        delta.v = _mm_sub_ps(object->position.v, origin);
                        float squared = Vector3::Dot3(&delta.x, &delta.x);
                        float dx = object->position.x - origin.m128_f32[0];
                        if (static_cast<int>(distances.InlineSize()) >= count)
                        {
                            double xDistance = dx;
                            if (xDistance * xDistance > *static_cast<float *>(distances.At(count - 1)))
                            {
                                int step = abs(offset);
                                if (offset > 0)
                                {
                                    upperDone = 1;
                                    offset = -step;
                                }
                                else
                                {
                                    lowerDone = 1;
                                    offset = step;
                                }
                            }
                        }
                        int slot = 0;
                        while (slot < static_cast<int>(distances.size()) && squared >= distances[slot])
                            ++slot;
                        distances.InsertAt(squared, slot);
                        result.InsertAt(key, slot);
                    }
                }
                int magnitude = abs(offset);
                if (magnitude % 2 != (offset > 0) || upperDone || lowerDone)
                    offset += offset / magnitude;
                else
                    offset = -offset;
            }
        }
    }
    return result;
}

template <class T> int ECBase::ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
        return -1;
    return it - this->begin();
}

// FUNCTION: 0x0067F660
int CCArea::ResortObjectByX(CGameObject *object)
{
    unsigned int displacedId;
    CGameObject *moving = object;
    unsigned int id = moving->CGameObject_data.Get();
    int index = objectIds.IndexOf(id);
    int count = objectIds.InlineSize();
    if (index >= 0 && index < count)
    {
        moving->AsObject();
        float x = reinterpret_cast<CCObject *>(moving->AsObject())->position.x;
        int next = index + 1;
        CCObject *neighbor;
        if (next != count && (!(neighbor = GetCCObjectById(*static_cast<unsigned int *>(objectIds.At(next)))) ||
                              !(neighbor->position.x >= x)))
        {
            do
            {
                if (index + 1 == count)
                    break;
                neighbor = GetCCObjectById(objectIds[index + 1]);
                if (!neighbor || !(neighbor->position.x < x))
                    break;
                displacedId = objectIds[index + 1];
                objectIds[index + 1] = objectIds[index];
                objectIds[index] = displacedId;
                ++index;
            } while (index >= 0);
        }
        else if (index != 0)
        {
            int previous = index - 1;
            neighbor = GetCCObjectById(*static_cast<unsigned int *>(objectIds.At(previous)));
            if (!neighbor || !(neighbor->position.x <= x))
            {
                do
                {
                    neighbor = GetCCObjectById(objectIds[index - 1]);
                    if (!neighbor || !(neighbor->position.x > x))
                        break;
                    displacedId = objectIds[index - 1];
                    objectIds[index - 1] = objectIds[index];
                    objectIds[index] = displacedId;
                    --index;
                } while (index != 0);
            }
        }
    }
    return 1;
}

#include "WStringMap.h"

typedef WStringMap<float> PresetWeights;
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);
template __declspec(noinline) float &PresetWeights::Map::operator[](const ECBase::ECString &);

static __forceinline bool NeedsPreset(const PresetWeights &weights, const ECBase::ECDynArray<ECBase::ECString> &presets)
{
    if (weights.map.size() > 0)
    {
        if (presets.Count() <= 2)
            return true;
    }
    return false;
}

static __forceinline void AddWeight(PresetWeights &weights, const ECBase::ECString &key, const float &amount)
{
    weights.map[key] += amount;
}

// FUNCTION: 0x006866A0
void CCArea::RebuildReverbPresetList()
{
    ECBase::ECDynArray<ECBase::ECString> &presets = reverbPresets;
    presets.Clear(false);
    if (!reverbPreset.empty())
        presets.push_back(reverbPreset);

    PresetWeights weights(0.0f);
    unsigned int count;
    if (reverbTriggerIds.RawFirst() == 0)
        count = 0;
    else
        count = reverbTriggerIds.RawLast() - reverbTriggerIds.RawFirst();

    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned id = reverbTriggerIds[i];
        CCTrigger *trigger = g_clientExoApp->GetTriggerById(id);
        if (!trigger)
            continue;
        CCTriggerAudioReverb *source = trigger->AsTriggerAudioReverb();
        if (!source)
            continue;

        ECBase::ECString name;
        name = source->reverbString;
        if (!name.empty() && reverbPreset != &name)
        {
            float weight = 1.0f;
            if (source->AsTriggerAudioVolume())
                weight = 0.15f;
            if (weights.Contains(name))
                AddWeight(weights, name, weight);
            else
                weights.map[name] = weight;
        }
    }

    while (NeedsPreset(weights, presets))
    {
        ECBase::ECString name;
        float best = -1.0f;
        PresetWeights::Iterator it;
        if (weights.map.empty())
        {
            it.valid = false;
        }
        else
        {
            it.it = weights.map.begin();
            it.valid = true;
        }

        while (it.valid)
        {
            float weight = weights.Value(it);
            if (weight > best)
            {
                best = weight;
                name = it.valid ? it.it->first : weights.name;
            }
            weights.Next(it);
        }

        if (best >= 0.0f)
        {
            presets.push_back(name);
            weights.map.erase(name);
        }
    }
}

// FUNCTION: 0x00687570
void CCArea::CreatePoolCreatures()
{
    Math::Vector4f position(65505.0f, 65505.0f, 0.0f);
    CreaturePoolMap::Cursor cursor = creaturePools.First();
    while (cursor.second)
    {
        ECBase::ECDynArray<unsigned int> *ids = creaturePools.GetValue(cursor);
        if (ids)
        {
            ECBase::ECString name(cursor.first->first);
            ECBase::ECString stem = name.Left(name.size() - 4);
            CResRef resource(name);
            for (unsigned i = 0; i < ids->size(); ++i)
            {
                if ((*ids)[i] == ~0u)
                {
                    CCObject *object = CreateObjectFromTemplate(6, resource, &position);
                    if (object && object->GetCreature())
                    {
                        unsigned id = object->CGameObject_data.Get();
                        (*ids)[i] = id;
                        CCCreature *creature = object->GetCreature();
                        creature->creaturePoolRef.Ensure(name);
                        object->SetTag(&((L"pool_" + stem) + static_cast<unsigned long>(i)));
                        object->SetActive(false);
                    }
                }
            }
        }
        creaturePools.Next(cursor);
    }
}

extern const unsigned int DAT_00AF046C;

static __forceinline Physics::IPhysicsScene *GetLevelPhysicsScene(Graphics::ISceneInstance *scene)
{
    return static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
}

// FUNCTION: 0x0067D850
bool CCArea::LoadLevelPhysics(Resources *resource)
{
    Gff4::ImageView image(resource->Data(), resource->Size());
    if (image.IsValid())
    {
        Gff4::StructReader root = image.GetRootStructReader();
        Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::EnvAreaPathfindExport);
        if (field)
        {
            GetLevelPhysicsScene(scene)->LoadEnvStatPhys(&root.GetStructField(field));
        }
    }
    if (!static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0))->IsStaticPhysicsLoaded())
    {
        ECBase::ECString name = resource->GetName();
        unsigned int dot = name.find_last_of(L".", name.npos);
        ECBase::ECString file = name.Left(dot);
        file.append(L".OPF");
        Resources physics = Resources::Find(file, DAT_00AF046C);
        if (physics.resource)
        {
            static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0))->LoadStaticPhysics(physics.Data(), true);
        }
    }
    return true;
}

template __declspec(noinline) void std::map<int, TeamMap *>::_Mybase::clear();

// The expansion list uses the pooled-list owner cleanup.
inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}

static __forceinline bool IsCurrentAreaToken(CCArea *self, const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return manager->GetObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name))) ==
           static_cast<SmartData::SmartObject *>(self);
}

static __forceinline void ClearAreaToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x0068A7E0
CCArea::~CCArea()
{
    for (unsigned i = 0; i < PooledVfxCount(pooledVfx); ++i)
    {
        unsigned objectId = PooledVfxAt(pooledVfx, i)->key;
        CCObject *obj = g_clientExoApp->GetObjectById(objectId);
        if (obj && obj->GetCreature())
            obj->GetCreature()->pooledVfxHandle = -1;
        VfxManager::Get()->Remove(PooledVfxAt(pooledVfx, i)->handle, false);
    }
    pooledVfx.Clear(false);
    if (IsCurrentAreaToken(this, L"Area"))
    {
        ClearAreaToken(L"Area");
    }
    DestroyContents();
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    objects->RemoveObject(CGameObject_data.Get());
    unsigned id = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(id, false);
    if (currentEvent)
    {
        delete currentEvent;
        currentEvent = 0;
    }
    if (redirectedEvent)
    {
        delete redirectedEvent;
        redirectedEvent = 0;
    }
    if (objectTimer)
    {
        delete objectTimer;
        objectTimer = 0;
    }
    {
        Graphics::ISceneInstance *areaScene = scene;
        EclipseGame::Get()->DestroyScene(areaScene);
    }
    if (physicsTriggerReport)
        delete physicsTriggerReport;
    if (frameEffects)
    {
        SetCurrentFrameEffects(false);
        delete frameEffects;
        frameEffects = 0;
        Renderer::FrameBufferEffects::ClearAreaColorCurve();
    }
    if (chunkManager_658)
    {
        delete chunkManager_658;
        chunkManager_658 = 0;
    }
    RemoveAllEffectsAndDropQuiet();
    if (effectList)
    {
        delete effectList;
        effectList = 0;
    }
    if (exploredMap)
    {
        delete exploredMap;
        exploredMap = 0;
    }
    creaturePools.ClearAndDeleteValues();
    teamMaps.entries.clear();
    VfxManager::Get()->ReleaseListedEffects();
    reverbPreset.Assign(L"");
    ApplyReverbPreset(0.0f);
    if (reverbTriggersNow)
    {
        delete reverbTriggersNow;
        reverbTriggersNow = 0;
    }
    if (reverbTriggersBefore)
    {
        delete reverbTriggersBefore;
        reverbTriggersBefore = 0;
    }
}

// Folded with 0x005CB3F0 (annotated in src/Core/StringMap.cpp).
NamedHashMap::NamedHashMap(AreaIdList *value) : Base(value)
{
}

typedef RoomDoorMap::Tree::_Mybase RoomDoorTree;
template <> RoomDoorTree::_Nodeptr RoomDoorTree::_Buynode();
template <> AreaIdList &AreaIdList::operator=(const AreaIdList &);

// Folded with 0x006889D0 (annotated in src/Core/Map.cpp).
RoomDoorMap::RoomDoorMap(AreaIdList ids)
{
    defaultValue = ids;
}

template <class T>
static __forceinline void WriteObjectList(Gff4::BlockRef &field, ECBase::ECDynArray<T *> &objects,
                                          Gff4::Handle &current)
{
    if (field.block)
    {
        field.ResizeList(objects.InlineSize());
        for (unsigned i = 0; i < objects.InlineSize(); ++i)
        {
            Gff4::Handle item;
            current = *static_cast<Gff4::Handle *>(field.GetStructListElement(&item, i));
            if (current.block)
                objects[i]->SaveToStruct(&current);
        }
    }
}

// FUNCTION: 0x00683C80
void CCArea::WriteToSave()
{
    ECBase::ECString name(GetResRef().ToCString());
    SaveGame *save = g_clientExoApp->saveGame;
    Gff4::Handle current;
    Gff4::BlockRef area = save->GetAreaStruct(name, false);
    current.block = 0;
    current.blockOffset = 0;
    current.typeWord = 0;
    if (area.block)
    {
        SEffectsHolder::WriteToSave(&area);
        {
            unsigned objectId = CGameObject_data.Get();
            area.SetUInt32(Gff4::FieldId::ObjectID, &objectId);
        }
        variableTable.WriteToSave(&area);
        Gff4::BlockRef placesField;
        Gff4::BlockRef creaturesField;
        Gff4::BlockRef triggersField;
        Gff4::BlockRef effectsListField;
        Gff4::BlockRef waypointsField;
        Gff4::BlockRef storesField;
        Gff4::BlockRef soundsField;
        area.GetStructListField(&placesField, Gff4::FieldId::SavegameAreaPlaceables);
        area.GetStructListField(&creaturesField, Gff4::FieldId::SavegameAreaCreatures);
        area.GetGenericListField(&triggersField, Gff4::FieldId::SavegameAreaTriggers);
        area.GetStructListField(&effectsListField, Gff4::FieldId::SavegameAreaAOEs);
        area.GetStructListField(&waypointsField, Gff4::FieldId::SavegameAreaWaypoints);
        area.GetStructListField(&storesField, Gff4::FieldId::SavegameAreaStores);
        area.GetStructListField(&soundsField, Gff4::FieldId::SavegameAreaSounds);
        ECBase::ECDynArray<CCCreature *> creatureObjects(0);
        ECBase::ECDynArray<CCTrigger *> triggerObjects(0);
        ECBase::ECDynArray<CCPlaceable *> placeableObjects(0);
        ECBase::ECDynArray<CCAreaOfEffectObject *> areaEffects(0);
        ECBase::ECDynArray<CCWayPoint *> waypointObjects(0);
        ECBase::ECDynArray<Store *> storeObjects(0);
        ECBase::ECDynArray<CCSoundObject *> soundObjects(0);
        for (unsigned i = 0; i < objectIds.InlineSize(); ++i)
        {
            CGameObject *obj = g_clientExoApp->GetGameObjectById(objectIds[i]);
            if (!obj)
                continue;
            if (obj->GetCreature())
            {
                if (!g_clientExoApp->GetParty()->IsInPartyPool(obj->CGameObject_data.Get()))
                    creatureObjects.push_back(obj->GetCreature());
            }
            else if (obj->AsTrigger())
            {
                triggerObjects.push_back(obj->AsTrigger());
            }
            else if (obj->AsPlaceable())
            {
                placeableObjects.push_back(obj->AsPlaceable());
            }
            else if (obj->AsAreaOfEffectObject())
            {
                areaEffects.push_back(obj->AsAreaOfEffectObject());
            }
            else if (obj->AsWayPoint())
            {
                waypointObjects.push_back(obj->AsWayPoint());
            }
            else if (obj->AsStore())
            {
                storeObjects.push_back(obj->AsStore());
            }
            else if (obj->AsSoundObject() && !obj->AsSoundObjectPannable())
            {
                soundObjects.push_back(obj->AsSoundObject());
            }
        }
        Gff4::RefOut generic;
        if (area.HasField(Gff4::FieldId::SavegameAreaMinCreatureImportance))
            area.SetInt32(Gff4::FieldId::SavegameAreaMinCreatureImportance, &importanceFilter);
        WriteObjectList(creaturesField, creatureObjects, current);
        if (triggersField.block)
        {
            triggersField.ResizeList(triggerObjects.size());
            for (unsigned i = 0; i < triggerObjects.size(); ++i)
            {
                generic = triggersField.GetGenericListElement(i);
                if (generic.block)
                {
                    Gff4::BlockRef &ref = reinterpret_cast<Gff4::BlockRef &>(generic);
                    ref.NewStructBlock(triggerObjects[i]->GetDataClass());
                    Gff4::Handle item;
                    current = *ref.ResolveStruct(&item);
                    if (current.block)
                        triggerObjects[i]->SaveToStruct(&current);
                }
            }
        }
        WriteObjectList(soundsField, soundObjects, current);
        WriteObjectList(placesField, placeableObjects, current);
        WriteObjectList(effectsListField, areaEffects, current);
        WriteObjectList(waypointsField, waypointObjects, current);
        WriteObjectList(storesField, storeObjects, current);
        if (area.HasField(Gff4::FieldId::SavegameAreaMap))
        {
            Gff4::BlockRef item;
            area.GetStructFieldRef(&item, Gff4::FieldId::SavegameAreaMap);
            if (item.block)
            {
                unsigned byteCount = 0;
                unsigned char *bits = static_cast<unsigned char *>(exploredMap->GetBits(&byteCount));
                item.ResizeList(byteCount);
                for (int i = 0; i < static_cast<int>(byteCount); ++i)
                    item.SetListUInt8(i, &bits[i]);
            }
        }
        if (area.HasField(Gff4::FieldId::SavegameAreaRoomsViewed))
        {
            Gff4::BlockRef item;
            area.GetStructFieldRef(&item, Gff4::FieldId::SavegameAreaRoomsViewed);
            if (item.block)
            {
                unsigned size = roomsViewed.InlineSize();
                item.ResizeList(size);
                for (unsigned i = 0; i < size; ++i)
                {
                    int roomId = static_cast<int>(roomsViewed[i]);
                    item.SetListElementDword(i, &roomId);
                }
            }
        }
    }
}

// Clone emits CCArea's compiler-generated copy constructor.
// FUNCTION: 0x0068C1E0 CCArea::CCArea

// FUNCTION: 0x00685430
float CCArea::GroundHeight(void *position, void *found, void *outPoint)
{
    const Vector3 &pos = *static_cast<const Vector3 *>(position);
    bool *hasGround = static_cast<bool *>(found);
    float result = pos.z;
    if (hasGround)
        *hasGround = false;
    if (scene)
    {
        Physics::IPhysicsScene *physics = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
        if (physics)
        {
            Math::Vector4f origin;
            {
                float startZ = pos.z;
                float startY = pos.y;
                origin.x = pos.x;
                origin.y = startY;
                origin.z = startZ + 3.0;
            }
            Math::Vector4f direction;
            direction.x = 0.0f;
            direction.y = 0.0f;
            direction.z = -1.0f;
            GroundHit hit;
            bool success = false;
            if (IsChunkedLayout())
            {
                if (physics->RaycastClosestRay(&hit, &origin.x, &direction.x, ~0u, 0x24) && !HasCollisionBit(hit, 24))
                    success = true;
            }
            else
            {
                if (physics->RaycastClosestRay(&hit, &origin.x, &direction.x, ~0u, 0x02000000))
                    success = true;
            }
            if (!success)
            {
                {
                    float positionZ = pos.z;
                    origin.z = positionZ + 100.0;
                }
                unsigned int i = 0;
                ECBase::ECDynArray<GroundHit> hits(0);
                physics->RaycastAllRay(&hits, &origin.x, &direction.x, 0x24, 0);
                float bestDistance = 65505.0f;
                unsigned int best = ~0u;
                if (i < hits.size())
                {
                    do
                    {
                        if (!HasCollisionBit(hits[i], 24))
                        {
                            float distance = pos.z;
                            const GroundHit::Point3 &contact = hits[i].point;
                            Vector3 point;
                            point.x = contact.x;
                            point.y = contact.y;
                            point.z = contact.z;
                            distance -= point.z;
                            distance = AbsoluteValue(distance);
                            if (distance < bestDistance)
                            {
                                best = i;
                                bestDistance = distance;
                            }
                        }
                        ++i;
                    } while (i < hits.size());
                    if (best != ~0u)
                    {
                        hit = &hits[best];
                        success = true;
                    }
                }
            }
            if (success)
            {
                Math::Vector4f aligned;
                Vector3 normal;
                result = hit.point.z;
                if (hasGround)
                    *hasGround = true;
                if (outPoint)
                {
                    normal.x = hit.normal.x;
                    normal.y = hit.normal.y;
                    normal.z = hit.normal.z;
                    reinterpret_cast<Vector3 *>(&aligned)->CopyXYZ(&normal);
                    static_cast<Math::Vector4f *>(outPoint)->v = aligned.v;
                }
            }
        }
    }
    return result;
}

template <> std::pair<std::set<int>::iterator, bool> std::set<int>::insert(const int &);
template <> std::set<int>::size_type std::set<int>::erase(const int &);

// FUNCTION: 0x00681750
void CCArea::SetEventEnabled(int event, int enable)
{
    if (!enable)
        disabledEvents.insert(event);
    else
        disabledEvents.erase(event);
}
