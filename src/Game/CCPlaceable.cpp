// The original translation unit of the object 0x0074BB10..0x007528D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include <set>
#include "SmartData/Attribute.h"
#include "TlkString.h"
#include "Core/ListQueue.h"
class ItemRepository;
struct EventListenerEntry;
struct AnimationRequest;
struct Command;

// Out-of-line specializations already defined in other plain .objs (verified in measure.map).
template <> SmartData::Attribute<bool>::Attribute(const bool &) throw();
template <> SmartData::Attribute<bool>::Attribute(const Attribute &) throw();
template <> SmartData::Attribute<float>::Attribute(const Attribute &) throw();
template <> SmartData::Attribute<TlkString>::Attribute(const LocString &);
template <> SmartData::Attribute<TlkString>::Attribute(const Attribute &);
template <> bool std::vector<void *>::empty() const;
template <> void ECBase::ECDynArray<unsigned int>::RemoveValue(const unsigned int &);
template <> bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int &);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &);
template <> ECBase::ECDynArray<EventListenerEntry *>::~ECDynArray();
template <> ECBase::ECDynArray<AnimationRequest *>::~ECDynArray();
template <> Core::ListQueue<Command *>::~ListQueue();
template <> std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::~_Tree();
#define NOMINMAX
#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
#include "dao_vc8_intrin.h"
#include <windows.h>
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <new>
#include <string.h>
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
#ifdef GetObject
#undef GetObject
#endif
#include "CCPlaceable.h"
#include "Math/MathEpsilon.h"
#include "CCObject.h"
#include "CGameObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CAppearance.h"
#include "AIMaster.h"
#include "ClientAIMaster.h"
#include "CRules.h"
#include "PlaceableStateTable.h"
#include "SoundManager.h"
#include "FloatyLayer.h"
#include "CutscenePlayer.h"
#include "ObjectTimer.h"
#include "EclipseGame.h"
#include "LodManager.h"
#include "Clock.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderable.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Pathfinding/World.h"
#include "World.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/AreaGridMap.h"
#include "Math/Point4f.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include "Math/Vector3.h"
#include "dao_x87.h"
#include "Angle.h"
#include "Math/Vector4f.h"
#include "ItemLocation.h"
#include "ItemPossessor.h"
#include "ItemRepository.h"
#include "ItemMove.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "CProjectile.h"
#include "CProjectileManager.h"
#include "CScriptEvent.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "CResRef.h"
#include "ResRef.h"
#include "Resources.h"
#include "LocString.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "FixedArray.h"
#include "ECMemory/ECMemory.h"
#include "Gff4/BlockRef.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "DisplayFloatyMessage.h"
#include "AcquireItemMessage.h"
#include "InventoryClosedMessage.h"
#include "HideFullScreenGUIMessage.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "Combat.h"
#include "MovementPath.h"
#include "Geometry.h"
#include "Journal.h"
#include "ECBase/ECDynArrayOps.h"
#include <intrin.h>
#include "IRoomLayout.h"
#include "CCCombatData.h"
#include "AnimationEvent.h"
#include "CCAreaOfEffectObject.h"
#include "EffectsHolder.h"
#include "CRoom.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "CurrentActionQueue.h"
#include "CSCommandHandler.h"
#include "CDataArrays.h"
#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "VisualEffectParams.h"
#include "SEffectsHolder.h"
#include "GameModeDialogData.h"
#include "AnimationRequest.h"
#include "Command.h"
#include "CVirtualMachine.h"
#include "Animation/AnimationManager.h"
#include "VfxManager.h"
#include "GdaTables.h"
#include "CAmbientDialogManager.h"
#include "ObjectMap.h"
#include "CGameObjectArray.h"
#include "EventListener.h"
#include "CCCreatureStats.h"
#include "SubActionPool.h"
#include "CClientOptions.h"
#include "AnimationPlacement.h"
#include "GameModeController.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <stdlib.h>
#include "CameraControllerExplore.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"
#include "CreatureProperty.h"
#include "CreatureProperties.h"
#include "Store.h"
#include "CItem.h"
#include "AnimBaseWield.h"
#include "Equipment.h"
#include "SlotItemLocation.h"
#include "GUI/GUIManager.h"
#include "Messages/Private/MessageHandler.h"
#include "ECFileAccess/Aliases.h"
#include "ItemTemplate.h"
#include "MapWithDescriptor.h"

// its element access is out of line (0x0074BF90, TemplateInstantiations.cpp)
template <> Math::Vector4f *FixedArray<Math::Vector4f>::At(unsigned int index) const;
template <>
inline void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::CreateMemberIterator();

Messages::ClassInfo CCPlaceable::s_classInfo = {-1, 0};

inline Resources::~Resources()
{
    Release();
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

extern CRules *g_rules;

extern CClientExoApp *g_clientExoApp;

extern LodManager g_lodManager;

extern unsigned int g_inventoryFlags;

extern const unsigned int DAT_00AF046C;

extern const float DAT_00B0F268;

extern const unsigned char DAT_00B59400;

int s_defaultWalkPatchSlot;

namespace ECBase
{
ECString operator+(const wchar_t *lhs, const ECString &rhs);

}

namespace Geometry
{
bool PointInPolygon2D(float *point, void *polygon);

}

namespace Messages
{
bool Send(Message *msg, void *receiver);

}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *registry);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

void __cdecl AddObjectNameField(void *builder, void *registry);

} // namespace SaveSchema

// Out-of-line STL/engine specializations present in the game binary.
template <> inline __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value)
{
    _Insert(end(), value);
}

template <>
inline __declspec(noinline) ItemRepository **SmartData::Attribute<
    ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &this->value;
}

namespace
{
struct TagRec
{
    int pad0[5];
    int length;
};

struct TemplateText
{
    ECBase::ECString value;
    __forceinline TemplateText(const char *text) : value(text)
    {
    }
    ~TemplateText()
    {
    }
    __forceinline operator const ECBase::ECString &() const
    {
        return value;
    }
};

struct InventoryFlagRestore
{
    unsigned int saved;
    InventoryFlagRestore(unsigned int bits) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    ~InventoryFlagRestore()
    {
        g_inventoryFlags = saved;
    }
};

class InventoryFlagsGuard
{
  public:
    unsigned int saved;
    __forceinline InventoryFlagsGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= 2;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

static __forceinline bool IsSetAndNotNone(ECBase::ECString &s)
{
    return s.size() != 0 && !s.EqualsNoCase("none");
}

struct PositionReference
{
    const Math::Vector4f &value;
    explicit __forceinline PositionReference(const Math::Vector4f &position) : value(position)
    {
    }
    __forceinline PositionReference(const PositionReference &other) : value(other.value)
    {
    }
};

__forceinline float Length3(__m128 delta)
{
    const float squared = (delta.m128_f32[1] * delta.m128_f32[1] + delta.m128_f32[0] * delta.m128_f32[0]) +
                          delta.m128_f32[2] * delta.m128_f32[2];
    return sqrtf(squared);
}

__forceinline bool CheckReach(const Math::Vector4f &origin, PositionReference creaturePosition,
                              PositionReference requestedPosition)
{
    const Math::Vector4f &target = creaturePosition.value;
    const __m128 center = _mm_load_ps(&origin.x);
    const __m128 toCreature = _mm_sub_ps(_mm_load_ps(&target.x), center);
    const float creatureDistance = Length3(toCreature);
    const bool withinReach = creatureDistance <= DAT_00B0F268;

    const Math::Vector4f &point = requestedPosition.value;
    const __m128 toPoint = _mm_sub_ps(_mm_load_ps(&point.x), center);
    const float pointDistance = Length3(toPoint);
    const bool creatureIsCloser = creatureDistance <= pointDistance;

    return withinReach || creatureIsCloser || (Math::Vector4f::Distance(point, target) < Math::EPSILON);
}

__forceinline void ApplyMask(Physics::PhysicsObject *obj, int mask)
{
    obj->SetGroupsMask(mask);
}

__forceinline void Decrement(int &n)
{
    n += -1;
}

__forceinline int Last(int n)
{
    Decrement(n);
    return n;
}

__forceinline int LastAgain(int n)
{
    return Last(n);
}

__forceinline int LastThird(int n)
{
    return LastAgain(n);
}

struct __declspec(align(16)) CellLocation
{
    Math::Vector4f pos;
    float x, y, z, w;
    int area;
    CellLocation()
    {
    }
};

__forceinline bool GetWalkPatchModelName(C2DASource *table, unsigned short row, ECBase::ECString *name)
{
    return table->GetStringByRowId(row, 0xfd8403d5, name);
}

__forceinline unsigned int &WalkPatchSlot(FixedArray<void *> &arr, unsigned int i)
{
    if (i >= arr.count)
        return *(unsigned int *)&s_defaultWalkPatchSlot;
    return ((unsigned int *)arr.data)[i];
}

__forceinline Graphics::IBaseObject *GetAnimCurrentModel(AnimBase *anim)
{
    return anim->modelLods->currentModel;
}

__forceinline void AssignLocString(LocString &dst, const LocString &rhs)
{
    dst.resolved = rhs.resolved;
    dst.stringId = rhs.stringId;
    dst.text = rhs.text;
    dst.tlkFlag = rhs.tlkFlag;
    dst.hasText = rhs.hasText;
    dst.isLiteral = rhs.isLiteral;
}

__forceinline bool ReadTableInt(C2DASource *table, unsigned short row, unsigned int column, int &out)
{
    return table->GetIntByRowId(row, column, &out);
}

__forceinline bool ReadTableFloat(C2DASource *table, unsigned short row, unsigned int column, float &out)
{
    return table->GetFloatByRowId(row, column, &out);
}

__forceinline bool ReadTableString(C2DASource *table, unsigned short row, unsigned int column, ECBase::ECString &out)
{
    return table->GetStringByRowId(row, column, &out);
}

__forceinline PlaceableStateTable *AcquireStateTableByName(PlaceableStateTableCache *cache,
                                                           const ECBase::ECString &name)
{
    return cache->Acquire(&name);
}

__forceinline SmartData::SmartObject *GetNamedTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    return tm->GetObject(tm->tokens.GetMemberId((void *)&name));
}

__forceinline void ClearNamedTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

__forceinline int LoadModelByRef(CCPlaceable *p, const ECBase::ECString &name, unsigned int param_2)
{
    return p->LoadModel((void *)&name, (void *)param_2);
}

__forceinline unsigned short GetPlaceableAppearance(const CCPlaceable *p)
{
    return p->appearance;
}

__forceinline unsigned int GetPlaceableLootableObjectId(const CCPlaceable *p)
{
    return p->lootableObjectId;
}

template <class T>
__forceinline unsigned char ReadByte(CResGFF *gff, unsigned int *h, const char *label, int *ok, T value)
{
    union {
        T field;
        unsigned int bits;
    } def;
    def.field = value;
    return gff->ReadFieldBYTE(h, (char *)label, ok, (unsigned char)def.bits);
}

template <class T> __forceinline int ReadInt(CResGFF *gff, unsigned int *h, const char *label, int *ok, T value)
{
    return gff->ReadFieldINT(h, (char *)label, ok, value);
}

template <class T>
__forceinline unsigned int ReadDword(CResGFF *gff, unsigned int *h, const char *label, int *ok, T value)
{
    return gff->ReadFieldDWORD(h, (char *)label, ok, value);
}

template <class T>
__forceinline T ReadIntValue(CResGFF *gff, unsigned int *h, const char *label, int *ok, const T &value)
{
    return (T)gff->ReadFieldINT(h, (char *)label, ok, value);
}

__forceinline bool IteratorValid(ItemIteratorHandle &it)
{
    return it.handle && (unsigned char)((ItemIteratorImpl *)it.handle)->IsValid();
}

__forceinline CCItem *IteratorCurrent(ItemIteratorHandle &it)
{
    if (it.handle)
        return ((ItemIteratorImpl *)it.handle)->Current();
    return 0;
}

__forceinline void IteratorNext(ItemIteratorHandle &it)
{
    if (it.handle)
        ((ItemIteratorImpl *)it.handle)->Next();
}

__declspec(align(16)) struct Quat4
{
    union {
        float v[4];
        char raw[16];
    };
};

} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, DisplayFloatyMessage, &CCPlaceable::HandleMessage>
    DisplayFloatyHandler;

template <> inline DisplayFloatyHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (CCPlaceable::*)(const DisplayFloatyMessage &)>(&CCPlaceable::HandleMessage));
}

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, InventoryClosedMessage,
                                                        &CCPlaceable::HandleMessage>
    InventoryClosedHandler;

template <> inline InventoryClosedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (CCPlaceable::*)(const InventoryClosedMessage &)>(&CCPlaceable::HandleMessage));
}

static __forceinline float Dot3(const Vector3f &a, const Vector3f &b, float offsetZ)
{
    return a.y * b.y + b.x * a.x + offsetZ * b.z;
}

static __forceinline float Dot3(const Math::Vector4f &offset, const __m128 &direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
}

// A free add: the member operator+ changes the order NearestPointOnSegment loads its two subtractions in.
static __forceinline Vector3f Sum(const Vector3f &a, const Vector3f &b)
{
    return Vector3f(_mm_add_ps(a.simd, b.simd));
}

static __forceinline float Square(float v)
{
    return v * v;
}

static __forceinline float LengthSquared(const Vector3f &v)
{
    return Square(v.y) + Square(v.x) + Square(v.z);
}

static __forceinline float Range(float &t, const double &hi, const double &lo)
{
    if (hi < t)
        t = static_cast<float>(hi);
    if (lo > t)
        t = static_cast<float>(lo);
    return t;
}

namespace Geometry
{
bool SegmentIntersection2D(const float *p0, const float *p1, const float *q0, const float *q1, float *out);

}

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

namespace
{
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

} // namespace

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object);

}

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

extern ECBase::ECString g_emptyString;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
}

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator _Where,
                                                                                const int &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    const int saved = _Val;
    insert(_Where, (size_type)1, saved);
    return (begin() + _Off);
}

__forceinline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

typedef Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage, &CCPlaceable::HandleMessage>
    AcquireItemHandler;

template <> inline AcquireItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (CCPlaceable::*)(const AcquireItemMessage &)>(&CCPlaceable::HandleMessage));
}

// The Tag attribute's copy (the call goes to 0x007510E0, folded with its value
// constructor) does not throw: no unwinding state is kept around it.
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const Attribute &) throw();

// The copy constructor copies only x, y and z of its Vector4f members (never w),
// each in member order: done in place in the following member's initializer.
static __forceinline void CopyXYZ(Math::Vector4f &dst, const Math::Vector4f &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// FUNCTION: 0x0074BB10
void CCPlaceable::SetFacingAngle(float angle)
{
    turning = 1;
    targetFacing = angle;
}

// FUNCTION: 0x0074BB30
int CCPlaceable::InitFromTemplate(void *a, int b, int c)
{
    if (LoadTemplate((ResRef *)a, false, (void *)c) != 0)
    {
        FinishLoad((unsigned int)b);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0074BB70
void CCPlaceable::OnPositionChanged(void *position, int flag)
{
    CCObject::OnPositionChanged(position, flag);
    CCObject::UpdateRoom();
}

// FUNCTION: 0x0074BB90
void CCPlaceable::ReleaseAnimationState()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
        anim->Unload();
    loadFinished = 0;
}

// From src/Core/0x0074BBC0_Geometry_SegmentIntersection2D.cpp
// FUNCTION: 0x0074BBC0
bool Geometry::SegmentIntersection2D(const float *p0f, const float *p1f, const float *q0f, const float *q1f,
                                     float *outf)
{
    double qy = q1f[1] - q0f[1];
    double px = p1f[0] - p0f[0];
    double py = p1f[1] - p0f[1];
    double qx = q1f[0] - q0f[0];
    float den = px * qy - qx * py;
    if (den == 0.0f)
    {
        return false;
    }
    double dy = p0f[1] - q0f[1];
    double dx = p0f[0] - q0f[0];
    float numT = dy * qx - dx * qy;
    float t = numT / den;
    float numU = dy * px - dx * py;
    float u = numU / den;
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f)
    {
        return false;
    }
    outf[0] = p0f[0] + t * px;
    outf[1] = p0f[1] + t * (p1f[1] - p0f[1]);
    return true;
}

// FUNCTION: 0x0074BCC0
bool CCPlaceable::DoorBlocks()
{
    if (active == 1 && stateTable != 0)
        return stateTable->GetBlockVis(state) != 0;
    return false;
}

// FUNCTION: 0x0074BCF0
bool CCPlaceable::CanGlow()
{
    return CCObject::CanGlow() ? true : false;
}

#pragma inline_depth(0)

// FUNCTION: 0x0074BD00
void CCPlaceable::SetGlow(int param_1)
{
    enum GlowMode
    {
        GlowOff = 0,
        GlowBlue = 1,
        GlowRed = 2,
    };
    static float s_glowColorMode1[3] = {70.0f / 255.0f, 70.0f / 255.0f, 170.0f / 255.0f};
    static float s_glowColorMode2[3] = {130.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f};
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        switch (param_1)
        {
        case GlowOff:
            anim->SetTintColor(&Vector3::Zero(), false);
            return;
        case GlowBlue:
            anim->SetTintColor((const Vector3 *)s_glowColorMode1, false);
            return;
        case GlowRed:
            anim->SetTintColor((const Vector3 *)s_glowColorMode2, false);
            return;
        }
    }
}

#pragma inline_depth()

// FUNCTION: 0x0074BD70
void CCPlaceable::SetIsBodyBag(int flag)
{
    if (flag != 0)
    {
        SetVisibilityTarget(0);
        SetVisibilityImmediate(0);
    }
    else
    {
        SetVisibilityTarget(1);
        SetVisibilityImmediate(1);
    }
    isBodyBag = flag;
}

// FUNCTION: 0x0074BDC0
void CCPlaceable::SetShownInRoom(unsigned char on)
{
    shownInRoom = on;
    CCObject::ApplyShownInRoomFlag();
}

// FUNCTION: 0x0074BDE0
void CCPlaceable::SetRoomSeenState(int *state)
{
    if (roomSeenState != *state)
    {
        roomSeenState = *state;
        UpdateGlow();
    }
}

// FUNCTION: 0x0074BE00
void CCPlaceable::OnItemAdded(void *item)
{
    ItemPossessor::OnItemAdded(item);
    inventory.NotifyObservers();
    SetObjectInteractive(1);
}

// FUNCTION: 0x0074BE30
bool CCPlaceable::HandleMessage(const ::DisplayFloatyMessage &msg_)
{
    DisplayFloatyMessage *msg = (DisplayFloatyMessage *)&msg_;
    FloatyLayer::Get()->AddMessageFloaty(this, (char *)msg + 8, 4, msg->colour, msg->duration);
    return true;
}

// From src/Messaging/0x0074BE60_InventoryClosedMessage_GetType.cpp
// FUNCTION: 0x0074BE60
void *InventoryClosedMessage::GetType()
{
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0)
    {
        InventoryClosedMessage::GetType::s_guard = InventoryClosedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x0074BEA0
inline __declspec(noinline) Messages::ClassInfo *CCPlaceable::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x0074BF00
template <> FixedArray<Math::Vector4f>::FixedArray(unsigned int size)
{
    data = 0;
    count = size;
    if (size > 0)
    {
        data = new Vector3f[size];
    }
}

// FUNCTION: 0x0074BF90
template <> Math::Vector4f *FixedArray<Math::Vector4f>::At(unsigned int index) const
{
    if (index >= count)
        return &s_default;
    return static_cast<Math::Vector4f *>(data) + index;
}

// FUNCTION: 0x0074BFB0
int CCPlaceable::LoadTemplate(ResRef *resref, bool flag, void *tag)
{
    CExoGFF *gff = new CExoGFF(resref, 0x7fc);
    if (gff->loaded == 0)
    {
        delete gff;
        {
            ECBase::ECString s;
            resref->ToString(&s);
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    const char *text = resref->ToCString();
    wsA = TemplateText(text);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    if (tag != 0 && ((TagRec *)tag)->length != 0)
    {
        this->SetTag(tag);
    }
    return 1;
}

static __forceinline unsigned int ImpactMaterialCrc(ECBase::ECString &material)
{
    return ((ECBase::ECString *)&material.Trim(L" \t"))->ToLowerAscii().Crc32();
}

// FUNCTION: 0x0074C110
void CCPlaceable::PlayImpactSound(int weaponMaterial, int eventId)
{
    ECBase::ECString w80;
    unsigned short app = appearance;
    ECBase::ECString w64;
    ECBase::ECString w48;
    if (g_rules->GetString(0x99, weaponMaterial, 0xb49ca166, &w48))
    {
        unsigned int crc = ImpactMaterialCrc(w48);
        if (g_rules->GetString(0x5d, app, crc, &w64))
        {
            SoundManager::Get()->PlayOneShot(&w64, (void *)eventId, false, 0);
        }
    }
}

// FUNCTION: 0x0074C2B0
void CCPlaceable::PlayOpenContainerSound()
{
    unsigned short a = appearance;
    ECBase::ECString s;
    if (g_rules->GetString(0x5d, a, 0x98094859, &s))
    {
        SoundManager::Get()->PlayOneShot(&s, 0, false, 0);
    }
}

// FUNCTION: 0x0074C360
bool CCPlaceable::OnAnimationEvent(void *eventPtr, bool skip)
{
    enum AnimationEventType
    {
        AnimEventAnimationDone = 0xd,
        AnimEventPlaceableSound = 0x1b,
    };
    int *event = (int *)eventPtr;
    switch (event[0])
    {
    case AnimEventAnimationDone:
        if (baseType == ScriptConst::PLACEABLE_TYPE_DOOR)
            doorMoving = 0;
        break;
    case AnimEventPlaceableSound: {
        ECBase::ECString key((const wchar_t *)event[7]);
        if (key.size() == 0)
            return false;
        CRules *rules = g_rules;
        C2DASource *table = rules->gdaStore->FindTable(0x5d);
        ECBase::ECString sound;
        bool found = table != 0 && table->GetStringByRowId(appearance, key.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
        if (found)
        {
            __declspec(align(16)) Vector3f pos;
            pos.x = position.x;
            pos.y = position.y;
            pos.z = position.z;
            AnimBase *anim = GetAnimation();
            if (anim)
            {
                if (GetAnimCurrentModel(anim))
                {
                    __declspec(align(16)) Math::Point4f c0, c1, c2, c3, c4, c5, c6, c7;
                    GetAnimCurrentModel(anim)->GetWorldBoundingBoxCorners(&c0, &c1, &c2, &c3, &c4, &c5, &c6, &c7);
                    Math::Vector4f diff, scaled, center;
                    Math::Vector4f::AddHomogeneous(
                        &center,
                        (const Math::Vector4f *)Math::Vector4f::ScaledXYZ(
                            &scaled.x, &Math::Vector4f::SubHomogeneous(&diff, &c0, &c6)->x, 0.5f),
                        &c6);
                    __declspec(align(16)) Vector3f v;
                    v.x = center.x;
                    v.y = center.y;
                    v.z = center.z;
                    *(__m128 *)&pos = *(__m128 *)&v;
                }
            }
            SoundManager::Get()->PlayOneShot(&sound, &pos, false, 0);
        }
        return true;
    }
    }
    return CCObject::OnAnimationEvent(eventPtr, skip);
}

// FUNCTION: 0x0074C720
short CCPlaceable::GetAction(unsigned int param_1)
{
    unsigned short result = ScriptConst::PLACEABLE_ACTION_INVALID;
    if (stateTable != 0)
    {
        result = stateTable->GetAction(state, param_1);
        if (result == ScriptConst::PLACEABLE_ACTION_DESTROY && plot != 0)
            return ScriptConst::PLACEABLE_ACTION_INVALID;
    }
    return result;
}

// FUNCTION: 0x0074C760
void CCPlaceable::RefreshActionLabels(bool enabled)
{
    if (g_rules != 0)
    {
        ECBase::ECString primaryText(L"");
        int labelA = 0;
        ECBase::ECString secondaryText(L"");
        int labelB = 0;
        unsigned short uVar1 = (unsigned short)GetAction(0);
        unsigned short uVar2 = (unsigned short)GetAction(1);
        if (uVar1 != 0)
        {
            g_rules->GetInt(100, uVar1, enabled ? 0x406341be : 0x7dfddc63, &labelA);
            if (labelA != 0)
            {
                primaryText = *LocString(labelA).GetText();
            }
            else
            {
                C2DASource *t = g_rules->gdaStore->FindTable(100);
                t->GetStringByRowId(uVar1, enabled ? 0xb49ca166 : 0xd528bdc9, &primaryText);
                primaryText = L"?" + primaryText;
            }
        }
        if (uVar2 != 0)
        {
            C2DASource *t = g_rules->gdaStore->FindTable(100);
            t->GetIntByRowId(uVar2, 0x406341be, &labelB);
            if (labelB != 0)
            {
                secondaryText = *LocString(labelB).GetText();
            }
            else
            {
                C2DASource *t2 = g_rules->gdaStore->FindTable(100);
                t2->GetStringByRowId(uVar2, 0xb49ca166, &secondaryText);
                secondaryText = L"?" + secondaryText;
            }
        }
        primaryAction.GetValueAddress()->AssignText(primaryText);
        primaryAction.NotifyObservers();
        secondaryAction.GetValueAddress()->AssignText(secondaryText);
        secondaryAction.NotifyObservers();
    }
}

// FUNCTION: 0x0074CA20
bool CCPlaceable::IsWithinCameraRange()
{
    static float s_range = 50.0f;
    if (!CCObject::IsWithinCameraRange())
        return false;
    if (World::DistanceToCamera(this) > s_range)
        return false;
    if (CCArea::IsCurrentAreaRoomLevel())
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party == 0)
            return false;
        return party->IsObjectInMemberRoom(this);
    }
    return true;
}

// FUNCTION: 0x0074CA70
bool CCPlaceable::IsRoomInView()
{
    return roomSeenState == 1 ? true : false;
}

// FUNCTION: 0x0074CA80
void CCPlaceable::UpdateInteractionMarker(bool force, bool highlightHeld)
{
    if ((highlightHeld || highlighted != 0) && CanGlow() && IsWithinCameraRange() && interactive != 0 &&
        baseType != ScriptConst::PLACEABLE_TYPE_DOOR && (unsigned char)IsActive() && deactivationPending == 0 &&
        visible != 0)
    {
        if (interactionMarker != 0)
            return;
        interactionMarker = FloatyLayer::Get()->AddFloaty(this, 1);
        return;
    }
    if (interactionMarker != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(interactionMarker);
        interactionMarker = 0;
    }
}

// FUNCTION: 0x0074CB30
void CCPlaceable::CacheBodyBagAppearanceType(void *creature_)
{
    if (bodyBagAppearanceType == 0)
    {
        CCCreature *creature = (CCCreature *)creature_;
        if (creature == 0)
            creature = g_clientExoApp->GetCreatureById(lootableObjectId);
        if (creature != 0)
            bodyBagAppearanceType = creature->appearance->appearanceType;
        else
            bodyBagAppearanceType = 0;
    }
}

// FUNCTION: 0x0074CB80
void CCPlaceable::GetBodyBagModelName(void *out, void *creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource *table = g_rules->gdaStore->FindTable(2);
    table->GetStringByRowId(bodyBagAppearanceType, 0xce39bfcd, out);
    ECBase::ECString *s = (ECBase::ECString *)out;
    if (((int *)out)[5] == 0)
    {
        *s = ECBase::ECString("PLC_BonePile_01_0");
    }
}

// FUNCTION: 0x0074CC30
float CCPlaceable::GetBodyBagPersonalSpace(void *creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource *table = g_rules->gdaStore->FindTable(2);
    float out = 0.0f;
    table->GetFloatByRowId(bodyBagAppearanceType, 0xb04db298, &out);
    return out;
}

// FUNCTION: 0x0074CC80
float CCPlaceable::GetModelTopHeight()
{
    AnimBase *anim = GetAnimation();
    if (anim == 0)
        return 0.0f;
    unsigned short app = appearance;
    float f = 0.0f;
    bool ok = g_rules->GetFloat(0x5d, app, 0xdd1f4c1, &f);
    if (!ok || f == 0.0f)
    {
        Graphics::IBaseObject *node = anim->modelLods->currentModel;
        if (node != 0 && node->AsRenderable() != 0)
        {
            Math::Point4f arr[8];
            Graphics::IRenderable *b = anim->modelLods->currentModel->AsRenderable();
            b->GetWorldBoundingBoxCorners(&arr[0], &arr[1], &arr[2], &arr[3], &arr[4], &arr[5], &arr[6], &arr[7]);
            float m = arr[0].z;
            if (arr[1].z > m)
                m = arr[1].z;
            if (arr[2].z > m)
                m = arr[2].z;
            if (arr[3].z > m)
                m = arr[3].z;
            if (arr[4].z > m)
                m = arr[4].z;
            if (arr[5].z > m)
                m = arr[5].z;
            if (arr[6].z > m)
                m = arr[6].z;
            if (arr[7].z > m)
                m = arr[7].z;
            return m - position.z;
        }
        return 0.0f;
    }
    return f;
}

// FUNCTION: 0x0074CE50
void CCPlaceable::UpdateTurn(float dt)
{
    if (turning != 0)
    {
        float target = targetFacing;
        float currentFacing = Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&orientation));
        float difference = target - currentFacing;
        float signedDelta = Angle::Wrap(difference, -180.0f, 180.0f);
        float newFacing = target;
        float magnitude = (float)fabs((double)signedDelta);
        if (!(magnitude > Math::EPSILON) || !(turnRate > 0.0f))
        {
            turning = 0;
        }
        else
        {
            const float &rate = turnRate;
            magnitude = rate * dt < magnitude ? rate * dt : magnitude;
            if (signedDelta < 0.0f)
                magnitude = magnitude * -1.0;
            newFacing = magnitude + currentFacing;
        }
        Math::Vector4f direction;
        {
            float radians = (float)(-newFacing * 0.017453279346227646);
            float sine, cosine;
            DAO_SinCos(radians, &sine, &cosine);
            direction.x = sine;
            direction.y = cosine;
            direction.z = 0.0f;
        }
        SetOrientation(&direction.v);
    }
}

// FUNCTION: 0x0074CFA0
void *CCPlaceable::FindItemByTag(void *tag)
{
    return inventory.Get()->FindByTag(*static_cast<const ECBase::ECString *>(tag));
}

// FUNCTION: 0x0074CFC0
void CCPlaceable::ForScript_SetLocName(const LocString &locName)
{
    nameAttribute.Set(locName);
    locName.CopyTo(placeableName.GetValueAddress());
    placeableName.NotifyObservers();
}

// From src/Game/0x0074D030_CCPlaceable_EventHandler.cpp
// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, void *data, int b, int c)
{
    if (type == 0x19)
    {
        CCItem *item = g_clientExoApp->GetItemById(a);
        if (item != 0)
        {
            MoveItemIn(item);
            return;
        }
    }
    else
    {
        CCObject::EventHandler(type, a, data, b, c);
    }
}

// FUNCTION: 0x0074D0A0
bool CCPlaceable::InMeleeReach(CCCreature *other, Math::Vector4f *pos)
{
    return CheckReach(position, PositionReference(other->position), PositionReference(*pos)) || false;
}

// FUNCTION: 0x0074D1B0
bool CCPlaceable::IsRemovedWhenDead()
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x5d);
    bool result = false;
    if (table != 0)
    {
        int out = 0;
        table->GetIntByRowId(appearance, 0x1deaa1ea, &out);
        result = out != 0;
    }
    return result;
}

// FUNCTION: 0x0074D200
unsigned char CCPlaceable::OnAnimEventAnimationDone(void *eventRecord)
{
    stateAnimationPlaying = 0;
    if (health <= 0)
    {
        if (IsRemovedWhenDead())
        {
            CCObject::SetVisibilityTarget(0);
            ForScript_DestroyObject(3000);
        }
    }
    return CCObject::OnAnimEventAnimationDone(eventRecord);
}

// FUNCTION: 0x0074D250
bool CCPlaceable::HasLosMask()
{
    bool r;
    if (baseType == ScriptConst::PLACEABLE_TYPE_DOOR)
    {
        ScriptVariableTable *sb = (ScriptVariableTable *)((char *)this + 0x2e0);
        if (sb != 0)
        {
            int key[2];
            key[0] = 0;
            key[1] = 0xc;
            {
                ECBase::ECString s = sb->ForScript_GetLocalString((const ScriptVariableKey *)key);
                r = IsSetAndNotNone(s);
            }
            if (r)
                return true;
        }
    }
    return false;
}

// Exe emits `xor al, al` on every return path (0x0074D392, 0x0074D3A7), so the return type really is bool.
// FUNCTION: 0x0074D350
bool CCPlaceable::SetCollisionBlocking(bool blocking)
{
    AnimBase *a = GetAnimation();
    if (a == 0)
        return false;
    AnimModelLods *l = a->modelLods;
    Graphics::IBaseObject *z = l->currentModel;
    if (z == 0)
        return false;
    GraphicsStructures::Object *r = (GraphicsStructures::Object *)((char *)z - 8);
    if (r == 0)
        return false;
    Physics::PhysicsObject *w = r->physicsObject;
    if (w == 0)
        return false;
    ApplyMask(w, blocking ? *(volatile int *)&collisionMask : 1);
    return false;
}

// FUNCTION: 0x0074D3B0 SmartData::Attribute<ItemRepository *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0074D3F0
template <>
void *SmartData::IndexedPointerMemberLookup<ItemRepository *>::GetMemberName(ItemRepository *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0074D470
template <> void FixedArray<Pathfinding::AreaGridEntry *>::DeleteElements()
{
    for (unsigned int i = 0; i < count; ++i)
    {
        Pathfinding::AreaGridEntry *e = Data()[i];
        if (e != 0)
        {
            e->~AreaGridEntry();
            ECMemory::Free(e);
        }
        Data()[i] = 0;
    }
}

// FUNCTION: 0x0074D4B0 SmartData::Attribute<ItemRepository *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x0074D510 SmartData::Attribute<ItemRepository *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0074D530
template <>
inline void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::CreateMemberIterator()
{
    void *owner = value;
    if (owner != 0)
    {
        void *mem = ::operator new(0xc);
        if (mem != 0)
        {
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)
                ->PointerArrayMemberIteratorImpl<ItemRepository>::PointerArrayMemberIteratorImpl();
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)->view = (ItemRepository *)owner;
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)->index = 0;
            return mem;
        }
    }
    return 0;
}

// FUNCTION: 0x0074D580
Math::Vector4f *CCPlaceable::GetStrikePoint(Math::Vector4f *out, int unused)
{
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    if (animBase != 0)
    {
        Graphics::IBaseObject *b = animBase->modelLods->currentModel;
        if (b != 0)
        {
            GraphicsStructures::ObjectNode *s = (GraphicsStructures::ObjectNode *)b->FindCrustHookNode(1);
            if (s != 0)
            {
                __declspec(align(16)) Math::Vector4f vv(0.0f, 0.0f, 0.0f, 1.0f);
                float *v = &vv.x;
                s->UpdateAndGetWorldTranslation(v);
                out->NormalizedW(v);
            }
        }
    }
    return out;
}

// From src/Game/0x0074D600_CCPlaceable_SaveToStruct.cpp
// FUNCTION: 0x0074D600
void CCPlaceable::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    saveStruct = (void *)GetMaxHealth();
    blk->SetInt32(Gff4::FieldId::SavegameObjectMaxHealth, &saveStruct);
    saveStruct = (void *)GetHealth();
    blk->SetInt32(Gff4::FieldId::SavegameObjectHealth, &saveStruct);
    saveStruct = (void *)(unsigned int)state;
    blk->SetUInt16(Gff4::FieldId::SavegameAreaPlaceableState, (unsigned short *)&saveStruct);
    *(unsigned char *)&saveStruct = interactive;
    blk->SetUInt8(Gff4::FieldId::SavegameAreaPlaceableUseable, &saveStruct);
    *(unsigned char *)&saveStruct = isBodyBag != 0;
    blk->SetUInt8(Gff4::FieldId::SavegameIsBodybag, &saveStruct);
    saveStruct = (void *)lootableObjectId;
    blk->SetUInt32(Gff4::FieldId::SavegameLootableObjectID, &saveStruct);
    if (blk->HasField(Gff4::FieldId::SavegameObjectRank))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectRank, &treasureRank);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectPickLock))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectPickLock, &pickLock);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectTreasureGroup, &treasureCategory);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType))
    {
        blk->SetUInt16(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType, &bodyBagAppearanceType);
    }
    if (blk->HasField(Gff4::FieldId::SavegameIsPlotGiver))
    {
        *(unsigned char *)&saveStruct = isPlotGiver;
        blk->SetUInt8(Gff4::FieldId::SavegameIsPlotGiver, &saveStruct);
    }
    inventory.Get()->SaveItemList(blk, Gff4::FieldId::SavegameItems);
    blk->SetInt32(Gff4::FieldId::SavegameTeamID, &teamId);
    if (blk->HasField(Gff4::FieldId::SavegameObjectInteractionRadius))
    {
        blk->SetFloat(Gff4::FieldId::SavegameObjectInteractionRadius, &interactionRadius);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectTrapDetected))
    {
        *(unsigned char *)&saveStruct = trapDetected;
        blk->SetUInt8(Gff4::FieldId::SavegameObjectTrapDetected, &saveStruct);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectDCDetectCheck))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectDCDetectCheck, &trapDetection);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectDCDisarmCheck))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectDCDisarmCheck, &trapDisarm);
    }
}

// FUNCTION: 0x0074D840
void CCPlaceable::UpdateAILevel()
{
    int level = -1;
    unsigned int id = CGameObject_data.Get();
    if (g_clientExoApp->GetPlaceableById(id) == this)
    {
        if ((unsigned char)IsActive())
        {
            level = 0;
            if (ForScript_IsDead() == 0)
            {
                CCPlayer *player = g_clientExoApp->player;
                if (player != 0)
                {
                    unsigned int myArea = areaId;
                    if (player->GetControlledCreatureAreaId() == myArea)
                        level = 1;
                }
            }
        }
    }
    g_clientExoApp->aiMaster->ForScript_SetAILevel(this, level);
}

static __forceinline IRoomLayout *GetLayout(CCArea &area, int id)
{
    return static_cast<IRoomLayout *>(area.GetRoomById(id));
}

// FUNCTION: 0x0074D8C0
void CCPlaceable::AIUpdate(float dt)
{
    DispatchAnimationEvents(false);
    int seen = 0;
    CCArea *area = Area();
    if (area != 0)
    {
        if (usesOwnRoom != 0)
        {
            IRoomLayout *ownRoom = GetLayout(*area, roomId);
            if (ownRoom != 0)
            {
                float darkness = ownRoom->GetDarknessLevel();
                if (!(unsigned char)Math::IsWithinTolerance(darkness, roomDarkness, Math::EPSILON))
                {
                    roomDarkness = darkness;
                    Graphics::IBaseObject *model = (Graphics::IBaseObject *)CCObject::GetCurrentModel();
                    if (model != 0)
                        model->SetTintAlpha(&roomDarkness);
                }
                seen = ownRoom->seenState;
            }
        }
        else
        {
            int firstState = 0;
            int secondState = 0;
            if (roomId1 != -1)
            {
                IRoomLayout *linkedRoom = GetLayout(*area, roomId1);
                if (linkedRoom != 0)
                    firstState = linkedRoom->seenState;
            }
            if (roomId2 != -1)
            {
                IRoomLayout *linkedRoom = GetLayout(*area, roomId2);
                if (linkedRoom != 0)
                    secondState = linkedRoom->seenState;
            }
            if (firstState == 1 || secondState == 1)
                seen = 1;
            else if (firstState == 2 || secondState == 2)
                seen = 2;
        }
    }
    collisionEventRaised = 0;
    if (seen == 0 || (room == 0 && usesOwnRoom != 0))
    {
        SetShownInRoom(0);
    }
    else
    {
        SetShownInRoom(1);
        ApplyFade(false);
    }
    SetRoomSeenState(&seen);
    UpdateTurn(dt);
}

// FUNCTION: 0x0074DA40
void CCPlaceable::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    objectTimer->Update();
    if (roomId == -1)
        CCObject::UpdateRoom();
    UpdateEffects();
    CCObject::StepCommands((int)t, (int)(t >> 32));
    ItemRepository *repo = *(ItemRepository **)inventory.GetValueAddress();
    DirtyFlaggable *df = (DirtyFlaggable *)((char *)repo + 0x48);
    if (df->dirty)
        df->vf04();
}

// FUNCTION: 0x0074DAA0
void CCPlaceable::RaisePlaceableCollisionEvent(unsigned int creatureId)
{
    if (creatureId == (unsigned int)g_clientExoApp->GetControlledCreatureId() && collisionEventRaised == 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
        if (creature != 0 && creature->movementController.state != 0)
        {
            collisionEventRaised = 1;
            CScriptEvent *ev = new CScriptEvent();
            if (ev != 0)
            {
                ev->type = ScriptConst::EVENT_TYPE_PLACEABLE_COLLISION;
                ev->creator = CGameObject_data.Get();
                ev->SetObject(0, creatureId);
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(),
                                                            (int)CGameObject_data.Get(), 10, ev);
            }
        }
    }
}

// FUNCTION: 0x0074DBA0
void CCPlaceable::ApplyWalkPatch(unsigned short param_1, int param_2)
{
    unsigned int idx = param_1;
    if (idx < walkPatches.count &&
        ((*(unsigned char *)&collisionMask & 1) == 0 || baseType == ScriptConst::PLACEABLE_TYPE_DOOR))
    {
        if (health <= 0 && IsRemovedWhenDead())
            return;
        int *piVar2;
        if (idx >= walkPatches.count)
            piVar2 = &s_defaultWalkPatchSlot;
        else
            piVar2 = (int *)walkPatches.data + idx;
        int *p = (int *)*piVar2;
        int extra;
        if (p != 0 && (extra = *p) != 0)
        {
            g_clientExoApp->pathfindingWorld->StampPatch(CGameObject_data.Get(), areaId, &position, &orientation,
                                                         (Pathfinding::Grid *)extra, param_2);
        }
    }
}

namespace
{
#pragma inline_depth(0)
struct RotationFrame
{
    Quaternion quat;
    __declspec(align(16)) Vector3 rot;
    __forceinline RotationFrame(Vector3 *up) : quat(Quaternion::FromTo(Vector3::UnitY(), up))
    {
    }
    ~RotationFrame()
    {
    }
};
#pragma inline_depth()

} // namespace

// FUNCTION: 0x0074DC40
bool CCPlaceable::Covers(float *point)
{
    unsigned int count = *(volatile unsigned int *)&walkPatches.count;
    if (state < count)
    {
        Pathfinding::Grid ***slot = (Pathfinding::Grid ***)&((int **)walkPatches.data)[state];
        Pathfinding::Grid **entry = *slot;
        if (entry)
        {
            Pathfinding::Grid *grid = *entry;
            if (grid && grid->rows && grid->columns)
            {
                FixedArray<Math::Vector4f> pts(4);
                __declspec(align(16)) Math::Vector4f tmp;
                __m128 *s = (__m128 *)grid->CellPosition(&tmp.x, 0, 0, false, 0);
                *(__m128 *)pts.At(0) = *s;
                s = (__m128 *)grid->CellPosition(&tmp.x, 0, LastThird(grid->columns), false, 0);
                *(__m128 *)pts.At(1) = *s;
                s = (__m128 *)grid->CellPosition(&tmp.x, LastThird(grid->rows), LastThird(grid->columns), false, 0);
                *(__m128 *)pts.At(2) = *s;
                s = (__m128 *)grid->CellPosition(&tmp.x, LastThird(grid->rows), 0, false, 0);
                *(__m128 *)pts.At(3) = *s;
                float half = grid->cellSize * 0.5;
                pts.At(0)->x -= half;
                pts.At(0)->y -= half;
                pts.At(1)->x += half;
                pts.At(1)->y -= half;
                float &x2 = pts.At(2)->x;
                x2 = (volatile float &)half + x2;
                float &y = pts.At(2)->y;
                y = (volatile float &)y + half;
                pts.At(3)->x -= half;
                float &y3 = pts.At(3)->y;
                y3 = (volatile float &)y3 + half;
                RotationFrame frame((Vector3 *)&orientation);
                *(__m128 *)&tmp =
                    _mm_add_ps(*(__m128 *)Quaternion::RotateVector(&frame.rot, &frame.quat, (Vector3 *)pts.At(0)),
                               *(__m128 *)&position);
                *(__m128 *)pts.At(0) = *(__m128 *)&tmp;
                *(__m128 *)&tmp =
                    _mm_add_ps(*(__m128 *)&position,
                               *(__m128 *)Quaternion::RotateVector(&frame.rot, &frame.quat, (Vector3 *)pts.At(1)));
                *(__m128 *)pts.At(1) = *(__m128 *)&tmp;
                *(__m128 *)&tmp =
                    _mm_add_ps(*(__m128 *)Quaternion::RotateVector(&frame.rot, &frame.quat, (Vector3 *)pts.At(2)),
                               *(__m128 *)&position);
                *(__m128 *)pts.At(2) = *(__m128 *)&tmp;
                *(__m128 *)&tmp =
                    _mm_add_ps(*(__m128 *)&position,
                               *(__m128 *)Quaternion::RotateVector(&frame.rot, &frame.quat, (Vector3 *)pts.At(3)));
                *(__m128 *)pts.At(3) = *(__m128 *)&tmp;
                return Geometry::PointInPolygon2D(point, &pts);
            }
        }
    }
    return false;
}

extern const double DAT_00B1BD60; // 2.5, used for the comparison

extern const float DAT_00B03B08; // 2.5f, stored when clamped

using Math::Vector4f;

static __forceinline __m128 TranslatePatchCenter(const Vector4f &pos, const Vector4f *rotated)
{
    __m128 left = _mm_load_ps(&pos.x);
    __m128 right = rotated->v;
    return _mm_add_ps(left, right);
}

struct PatchOtherCorners
{
    Vector4f lowerRight, upperLeft;
    PatchOtherCorners()
    {
    }
};

// FUNCTION: 0x0074DFB0
int CCPlaceable::GetPatchUseSpot(const Vector4f *input, Vector4f *out, float radius, Vector4f *first, Vector4f *second,
                                 float *squaredRadius)
{
    Vector4f pos, center, scaled;
    Vector4f lowerLeft, upperRight;
    Vector4f direction;
    PatchOtherCorners otherCorners;
    Vector4f temp;
    Vector4f forward;
    if (state >= walkPatches.count)
        return 0;
    Pathfinding::AreaGridEntry *patch = static_cast<Pathfinding::AreaGridEntry *>(*walkPatches.At(state));
    if (!patch)
        return 0;
    Pathfinding::Grid *grid = patch->grid;
    if (!grid)
        return 0;

    pos.x = position.x;
    pos.y = position.y;
    pos.z = position.z;
    forward.x = orientation.x;
    forward.y = orientation.y;
    forward.z = orientation.z;
    Quaternion q = Quaternion::FromTo(Vector3::UnitY(), reinterpret_cast<const Vector3 *>(&forward));

    // Extend the grid corner positions by half a unit to reach the patch boundary.
    grid->CellPosition(&lowerLeft.x, 0, 0, false, 0);
    lowerLeft.x -= 0.5;
    lowerLeft.y -= 0.5;
    grid->CellPosition(&otherCorners.upperLeft.x, grid->rows - 1, 0, false, 0);
    otherCorners.upperLeft.x -= 0.5;
    otherCorners.upperLeft.y += 0.5;
    grid->CellPosition(&upperRight.x, grid->rows - 1, grid->columns - 1, false, 0);
    upperRight.x += 0.5;
    upperRight.y += 0.5;
    grid->CellPosition(&otherCorners.lowerRight.x, 0, grid->columns - 1, false, 0);
    otherCorners.lowerRight.x += 0.5;
    otherCorners.lowerRight.y -= 0.5;

    center.v = _mm_sub_ps(upperRight.v, lowerLeft.v);
    center.DivideInPlace(2.0f);
    center.v = _mm_add_ps(center.v, lowerLeft.v);

    Vector4f *rotated = Quaternion::RotateVector(&temp, &q, reinterpret_cast<const Vector3 *>(&center));
    center.v = TranslatePatchCenter(pos, rotated);
    rotated = Quaternion::RotateVector(&temp, &q, reinterpret_cast<const Vector3 *>(&lowerLeft));
    lowerLeft.v = _mm_add_ps(rotated->v, pos.v);
    rotated = Quaternion::RotateVector(&temp, &q, reinterpret_cast<const Vector3 *>(&otherCorners.upperLeft));
    otherCorners.upperLeft.v = _mm_add_ps(rotated->v, pos.v);
    rotated = Quaternion::RotateVector(&temp, &q, reinterpret_cast<const Vector3 *>(&upperRight));
    upperRight.v = _mm_add_ps(rotated->v, pos.v);
    rotated = Quaternion::RotateVector(&temp, &q, reinterpret_cast<const Vector3 *>(&otherCorners.lowerRight));
    otherCorners.lowerRight.v = _mm_add_ps(rotated->v, pos.v);

    bool hit = Geometry::SegmentIntersection2D(&center.x, &input->x, &lowerLeft.x, &otherCorners.upperLeft.x, &out->x);
    if (!hit)
        hit = Geometry::SegmentIntersection2D(&center.x, &input->x, &otherCorners.upperLeft.x, &upperRight.x, &out->x);
    if (!hit)
        hit = Geometry::SegmentIntersection2D(&center.x, &input->x, &upperRight.x, &otherCorners.lowerRight.x, &out->x);
    if (!hit)
        hit = Geometry::SegmentIntersection2D(&center.x, &input->x, &otherCorners.lowerRight.x, &lowerLeft.x, &out->x);

    center.z = input->z;
    out->z = input->z;
    const float major = static_cast<float>(grid->rows > grid->columns ? grid->rows : grid->columns) * grid->cellSize;
    const float minor = static_cast<float>(grid->rows < grid->columns ? grid->rows : grid->columns) * grid->cellSize;
    *squaredRadius = major * major * 0.25 + minor * minor * 0.25;

    int result;
    if (hit)
    {
        result = 1;

        temp.v = _mm_sub_ps(out->v, center.v);
        Vector3::Normalized(&direction, &temp);
        float extra = 0.0f;
        if (baseType == 1)
        {
            if (!HasLosMask())
            {
                float clamp = static_cast<float>(major * 3.0 * 0.25);
                if (clamp > DAT_00B1BD60)
                    extra = DAT_00B03B08;
                else
                    extra = clamp;
            }
            else
                extra = 0.25f;
        }
        float clearance = extra + radius + GetInteractionRadius();

        scaled.x = direction.x * clearance;
        scaled.y = direction.y * clearance;
        scaled.z = direction.z * clearance;
        out->v = _mm_add_ps(out->v, scaled.v);
        float dist = Math::Vector4f::DistanceSquared(out, &center);
        if (Math::Vector4f::DistanceSquared(input, &center) < dist)
        {
            out->v = input->v;
            result = -1;
        }
        else
        {
            float dot = Vector3::Dot3(&forward.x, &direction.x);
            direction.x = forward.x;
            direction.y = forward.y;
            direction.z = forward.z;
            if (dot < 0.0f)
            {
                scaled.x = direction.x * -1.0;
                scaled.y = direction.y * -1.0;
                scaled.z = direction.z * -1.0;
                direction.v = scaled.v;
                dot = dot * -1.0;
            }
            double offset = dot + 0.5 + radius;
            const Vector4f *scaledResult = static_cast<const Vector4f *>(
                Vector3::Scale3(&temp, &direction.x, static_cast<float>(GetInteractionRadius() + offset)));
            first->v = _mm_add_ps(scaledResult->v, center.v);
            scaledResult = static_cast<const Vector4f *>(
                Vector3::Scale3(&temp, &direction.x, static_cast<float>(-(GetInteractionRadius() + offset))));
            second->v = _mm_add_ps(scaledResult->v, center.v);
        }
    }
    else
    {
        result = 0;
        float dist = Math::Vector4f::DistanceSquared(&center, input);
        if (Math::Vector4f::DistanceSquared(&center, &lowerLeft) > dist)
        {
            out->v = input->v;
            result = -1;
        }
    }
    return result;
}

// FUNCTION: 0x0074E5E0
void CCPlaceable::StampTrapPatch()
{
    if ((unsigned int)state < (unsigned int)walkPatches.count)
    {
        int *&piVar1 = ((int **)walkPatches.data)[state];
        if (piVar1 != 0)
        {
            int *patch = (int *)*piVar1;
            if (patch != 0)
            {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch((int)CGameObject_data.Get(), areaId, &position,
                                                                      &orientation, patch, 0);
            }
        }
    }
}

// FUNCTION: 0x0074E640
void CCPlaceable::UnstampTrapPatch()
{
    unsigned int idx = state;
    if (idx < walkPatches.count)
    {
        int *const volatile *slot = &((int **)walkPatches.data)[idx];
        int *piVar1 = *slot;
        if (piVar1 != 0)
        {
            void *patch = (void *)*piVar1;
            if (patch != 0)
            {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch(CGameObject_data.Get(), areaId, &position,
                                                                      &orientation, patch, 1);
            }
        }
    }
}

// Folded with CCCreature::SetPlotDestination (0x0069F1E0).
void CCPlaceable::SetPlotDestination(bool value)
{
    if (isPlotDestination != value)
    {
        isPlotDestination = value;
        UpdatePlotMarker();
    }
}

// FUNCTION: 0x0074E6A0
void CCPlaceable::SetPlotGiver(bool flag)
{
    if (flag != isPlotGiver)
    {
        isPlotGiver = flag;
        Journal *journal = g_clientExoApp->GetJournal();
        if (journal != 0)
        {
            unsigned int id = CGameObject_data.Get();
            if (flag)
            {
                journal->AddPlotGiver(id);
                UpdatePlotMarker();
                return;
            }
            journal->RemovePlotGiver(id);
        }
        UpdatePlotMarker();
    }
}

// FUNCTION: 0x0074E710
void CCPlaceable::HandleEmptiedContainer()
{
    int flag = cannotAddItems;
    if (flag != 0)
    {
        int count = inventory.Get()->ItemLocation::GetItemCount();
        if (count == 0)
        {
            SetObjectInteractive(0);
            if (lootableObjectId != 0xffffffff)
            {
                CCCreature *creature = g_clientExoApp->GetCreatureById(lootableObjectId);
                ECBase::ECString name;
                GetBodyBagModelName(&name, creature);
                bool param = name.EqualsNoCase(L"plc_bagcoin03_0");
                if (creature != 0)
                    creature->HandleEmptiedBodyBag(param);
                if (param)
                    ForScript_DestroyObject(0);
            }
            if (dieWhenEmpty != 0)
                ForScript_DestroyObject(0);
        }
    }
    int count2 = inventory.Get()->ItemLocation::GetItemCount();
    if (count2 == 0)
        RemoveInteractiveEffect();
}

// FUNCTION: 0x0074E850
void CCPlaceable::UpdateDoorCollision(bool param_1)
{
    static float s_doorOpenModelValue = 0.6f;
    if (baseType == ScriptConst::PLACEABLE_TYPE_DOOR)
    {
        bool blocks = DoorBlocks();
        SetCollisionBlocking(blocks);
        int mode = g_clientExoApp->GetGameMode();
        if (!blocks && (param_1 || (mode != ScriptConst::GM_DIALOG && mode != ScriptConst::GM_CUTSCENE)))
        {
            SetFadeScale(s_doorOpenModelValue);
            return;
        }
        SetFadeScale(1.0f);
    }
}

// FUNCTION: 0x0074E8D0
bool CCPlaceable::HandleMessage(const ::InventoryClosedMessage &)
{
    HandleEmptiedContainer();
    return true;
}

// FUNCTION: 0x0074E8E0
void CCPlaceable::SetCurrentHealth(int value, int flag)
{
    if (value > 0)
    {
        this->health = value;
        return;
    }
    ItemLocation *loc = inventory.Get();
    if (loc->ItemLocation::GetItemCount() == 0)
        SetObjectInteractive(0);
    if (IsRemovedWhenDead())
    {
        ApplyWalkPatch(state, 1);
        SetCollisionBlocking(false);
    }
    this->health = value;
}

// FUNCTION: 0x0074E940
bool CCPlaceable::ShouldShowInteractiveEffect()
{
    bool result = false;
    if (interactive != (unsigned char)result)
    {
        ItemLocation *loc = inventory.Get();
        if (loc->ItemLocation::GetItemCount() != 0)
        {
            int act = (unsigned short)GetAction(0);
            if (act == ScriptConst::PLACEABLE_ACTION_OPEN_INVENTORY || act == ScriptConst::PLACEABLE_ACTION_UNLOCK)
                result = true;
            else
                result = false;
        }
    }
    return result;
}

// FUNCTION: 0x0074E990
void CCPlaceable::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler *h = (DisplayFloatyHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->DisplayFloatyHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0)
    {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(CCPlaceable::StaticClassInfo(), &DisplayFloatyMessage::s_classInfo, h);
}

// FUNCTION: 0x0074EA10
void CCPlaceable::RegisterHandler_InventoryClosedMessage()
{
    InventoryClosedHandler *h = (InventoryClosedHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->InventoryClosedHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((InventoryClosedMessage::GetType::s_guard & 1) == 0)
    {
        InventoryClosedMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        InventoryClosedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &InventoryClosedMessage::s_classInfo, h);
}

typedef SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
    NamedMembersAttr;

static __forceinline void RegisterNamedMember(NamedMembersAttr *table, const ECBase::ECString &name, void *attr)
{
    unsigned int h = Crc32Wide(name.c_str(), name.size());
    table->AddMember(h, attr);
    table->SetMemberName((ECBase::ECString *)&name, h);
}

// FUNCTION: 0x0074EA90
void CCPlaceable::InitFields()
{
    RegisterClass();
    RegisterNamedMember(this, L"IsPlaceable", &isPlaceable);
    RegisterNamedMember(this, L"PlaceableName", &placeableName);
    RegisterNamedMember(this, L"PrimaryAction", &primaryAction);
    RegisterNamedMember(this, L"SecondaryAction", &secondaryAction);
    turnRate = 0.0f;
    autoRemoveKey = 1;
    trapDisarmable = 1;
    reserved61C = 1;
    cannotAddItems = 1;
    usesOwnRoom = 1;
    spawnHandled = 0;
    reserved60C = 0;
    trapDetected = 0;
    reserved5F4 = 0;
    pickLock = 10;
    keyRequired = 0;
    reserved604 = 0;
    reserved5F0 = 0;
    groundPile = 0;
    isPlotGiver = 0;
    isBodyBag = 0;
    reserved608 = 0;
    dieWhenEmpty = 0;
    collisionEventRaised = 0;
    loadFinished = 0;
    isStatic = 0;
    appearance = 0;
    reserved640 = 5;
    state = 0;
    baseType = ScriptConst::PLACEABLE_TYPE_INVALID;
    reinterpret_cast<CResRef &>(artMode).SetFromWideCString(L"");
    LocString().CopyTo(&locString590);
    LocString().CopyTo(&locPopupText);
    roomDarkness = 0.0f;
    stateTable = 0;
    RegisterNamedMember(this, L"Inventory", &inventory);
    trapCreator = 0xffffffff;
    trapDetection = 0;
    trapFlag = 0;
    trapDisarm = 0;
    trapDisarmable = 1;
    trapDetectable = 1;
    trapOneShot = 1;
    reserved634 = 0;
    trapType = 0xff;
    health = 0;
    maxHealth = 0;
    lootableObjectId = 0xffffffff;
    bodyBagAppearanceType = 0;
    stateTable = 0;
    state = 0;
    reserved688 = 0;
    stateAnimationPlaying = 0;
    action = ScriptConst::PLACEABLE_ACTION_INVALID;
    roomId1 = -1;
    roomId2 = -1;
    doorMoving = 0;
    if (CGameObject_data.Get() == -1)
        noObjectId = 1;
    else
        noObjectId = 0;
    ItemRepository *repo = new ItemRepository(CGameObject_data.Get());
    inventory.Set(repo);
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
    height = 0.0f;
    targetFacing = 0.0f;
    treasureRank = 0;
    treasureCategory = 0;
    interactionMarker = 0;
    collisionMask = -1;
    turning = 0;
    roomSeenState = 1;
    vf68();
}

// FUNCTION: 0x0074EFE0
unsigned int CCPlaceable::LoadFromAreaInstance(CResGFF *gff, unsigned int *structHandle, Gff4::BlockRef *blockRef,
                                               unsigned int param4, int param5)
{
    int success;
    ResRef templateRef;
    unsigned int result = 0;
    if (gff)
    {
        reinterpret_cast<CResRef &>(templateRef)
            .CopyLowered(reinterpret_cast<const CResRef &>(
                gff->ReadFieldCResRef(structHandle, (char *)"TemplateResRef", &success, CResRef(""))));
        if (success)
            result = LoadTemplate(&templateRef, false, (void *)param5);
        if (CResRef(reinterpret_cast<const CResRef &>(gff->ref68)).IsNotEqual(&templateRef))
            result |= ReadFields(gff, structHandle, 2);
        else
            result |= 1;
    }
    else
    {
        if (!blockRef->block)
            goto done;
        InventoryFlagsGuard guard;
        unsigned int defaultValue = 0;
        reinterpret_cast<CResRef &>(templateRef)
            .CopyLowered(CResRef(blockRef->GetStringById(3, *(const ECBase::ECString *)&defaultValue)));
        result = LoadTemplate(&templateRef, true, (void *)param5);
        result |= LoadFromStruct(blockRef);
    }
done:
    if (result)
        FinishLoad(param4);
    return result;
}

void CCObject::SetPlotGiver(bool)
{
}

// From src/Game/0x0074F200_CCPlaceable_SetActive.cpp
// FUNCTION: 0x0074F200
void CCPlaceable::SetActive(unsigned char active)
{
    CCObject::SetActive(active);
    if (active)
    {
        ApplyWalkPatch(state, false);
        return;
    }
    ApplyWalkPatch(state, true);
}

namespace
{
struct PatchUseResult
{
    float distanceSquared;
    int status;
};

static __forceinline PatchUseResult QueryPatchSpot(CCPlaceable *placeable, const Math::Vector4f *target,
                                                   Math::Vector4f *out, float radius, Math::Vector4f *first,
                                                   Math::Vector4f *second)
{
    float distanceSquared = 0.0f;
    const int status = placeable->GetPatchUseSpot(target, out, radius, first, second, &distanceSquared);
    PatchUseResult result = {distanceSquared, status};
    return result;
}

static __forceinline bool CheckSpotSightAtGridHeight(CCPlaceable *placeable, CCObject *attacker, CCArea *area,
                                                     Math::Vector4f *spot)
{
    spot->z = area->GetGridHeightAt(spot);
    unsigned int ignoreId = placeable->CGameObject_data.Get();
    return Combat::LineOfSight(attacker, placeable, ignoreId, spot);
}

} // namespace

// FUNCTION: 0x0074F240
unsigned char CCPlaceable::MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float radius, bool claim,
                                         int skipPrimarySpots)
{
    static float s_useSpotExtraRadius = 5.0f;
    CCArea *area = Area();
    CCObject *attacker = g_clientExoApp->GetObjectById(attackerId);
    if (area == 0 || attacker == 0)
        return false;

    Math::Vector4f spot;
    spot.x = attacker->position.x;
    spot.y = attacker->position.y;
    spot.z = attacker->position.z;
    Math::Vector4f firstAlternate(0.0f, 0.0f, 0.0f);
    Math::Vector4f secondAlternate(0.0f, 0.0f, 0.0f);
    const PatchUseResult query = QueryPatchSpot(this, &spot, out, radius, &firstAlternate, &secondAlternate);
    const int patchResult = query.status;
    float distanceSquared = query.distanceSquared;
    if (patchResult == 0)
    {
        if (lootableObjectId != 0xffffffff)
            radius = GetBodyBagPersonalSpace(0) + 0.5 + s_useSpotExtraRadius + radius;
        else
            radius = radius * 4.0;
        spot.z = position.z;
        if (Math::Vector4f::DistanceSquared(&spot, &position) > static_cast<double>(radius) * radius)
        {
            Math::Vector4f diff(_mm_sub_ps(spot.v, position.v));
            Vector3::Normalized(&spot, &diff);
            diff.x = radius * spot.x;
            diff.y = radius * spot.y;
            diff.z = radius * spot.z;
            out->v = _mm_add_ps(diff.v, position.v);
        }
        else
        {
            out->v = spot.v;
        }
    }

    if (patchResult != -1 && attacker->GetCreature() != 0)
    {
        bool found = false;
        MovementPath *movement = attacker->GetCreature()->Movement();
        bool checkSight = baseType == 1;
        unsigned int areaId = attacker->areaId;
        if (skipPrimarySpots == 0)
        {
            found = movement->IsFree(out, areaId, 0, 0);
            if (found && checkSight)
            {
                found = CheckSpotSightAtGridHeight(this, attacker, area, out);
            }
        }
        if (!found && patchResult == 1)
        {
            spot.x = firstAlternate.x;
            spot.y = firstAlternate.y;
            spot.z = firstAlternate.z;
            if (skipPrimarySpots == 0)
            {
                found = movement->IsFree(&spot, areaId, 0, 0);
                if (found && checkSight)
                {
                    found = CheckSpotSightAtGridHeight(this, attacker, area, &spot);
                }
            }
            if (!found)
            {
                spot.v = secondAlternate.v;
                found = movement->IsFree(&spot, areaId, 0, 0);
                if (found && checkSight)
                {
                    found = CheckSpotSightAtGridHeight(this, attacker, area, &spot);
                }
            }
            if (found)
                out->v = spot.v;
        }
        if (found)
        {
            float searchRadius;
            if (!checkSight)
                searchRadius = 3.0f;
            else
                searchRadius = 1.5f;
            bool success = area->GetSafeLocation(out, searchRadius, attacker->GetCreature()->Movement(), 0, out, true,
                                                 0, 0.0f) != 0;
            if (success)
                return success;
        }
        const float distance = static_cast<float>(sqrt(static_cast<double>(distanceSquared)));
        const float minimumDistance = 1.0 > distance ? 1.0f : distance;
        float fallbackRadius = minimumDistance + 0.5 + radius + GetInteractionRadius();
        return area->GetSafeLocation(&position, fallbackRadius, attacker->GetCreature()->Movement(), 0, out, false, 0,
                                     0.0f) != 0;
    }
    return true;
}

static __forceinline Math::Vector4f *PlaceablePointAt(ECBase::ECDynArray<Math::Vector4f *> &points, unsigned index)
{
    const void *slot;
    if (index < points.InlineSize())
        slot = &points.CheckedAt(index);
    else
        slot = &ECBase::ECDynArray<Math::Vector4f *>::s_default;
    Math::Vector4f *vertex;
    memcpy(&vertex, slot, sizeof vertex);
    return vertex;
}

// FUNCTION: 0x0074F650
void *CCPlaceable::GetNearestPointInList(void *out, void *query)
{
    Math::Vector4f *result = static_cast<Math::Vector4f *>(out);
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    int count = positionList.size();
    if (count == 0)
    {
        result->v = position.v;
        return result;
    }
    float bestDistance = FLT_MAX;
    unsigned bestIndex = 0;
    for (int i = 0; i < count; ++i)
    {
        Math::Vector4f *vertex = PlaceablePointAt(positionList, i);
        __m128 vertexValue = vertex->v;
        Math::Vector4f delta;
        delta.v = _mm_sub_ps(static_cast<Math::Vector4f *>(query)->v, vertexValue);
        float squared = delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
        volatile float root = static_cast<float>(sqrt(static_cast<double>(squared)));
        float distance = root;
        if (distance < bestDistance)
        {
            bestIndex = i;
            bestDistance = distance;
        }
    }
    const Math::Vector4f &nearest = *PlaceablePointAt(positionList, bestIndex);
    result->v = nearest.v;
    return result;
}

// FUNCTION: 0x0074F7A0
void CCPlaceable::AddToScene(void *scene)
{
    CCObject::AddToScene(scene);
    int local_48 = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(0x5d);
    unsigned short app = appearance;
    if (table->GetIntByRowId(app, 0xe19f98b1, &local_48))
    {
        if (local_48 != 0 || collisionMask == -1)
        {
            AnimBase *anim = GetAnimation();
            if (anim != 0)
            {
                Graphics::IBaseObject *r = anim->modelLods->currentModel;
                if (r != 0)
                {
                    GraphicsStructures::Object *obj = (GraphicsStructures::Object *)((char *)r - 8);
                    if (obj != 0)
                    {
                        Physics::PhysicsObject *phys = obj->physicsObject;
                        if (phys != 0)
                        {
                            if (local_48 != 0)
                            {
                                phys->CreateTriggerShapes(0.2f);
                            }
                            if (collisionMask == -1)
                            {
                                collisionMask = phys->GetGroupsMask();
                                ApplyWalkPatch(state, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        int local_44 = -1;
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        CCArea *area = GetArea();
        if (area != 0 && world != 0)
        {
            CellLocation cell;
            cell.x = 0.0f;
            cell.y = 0.0f;
            cell.z = 0.0f;
            cell.area = (int)area->CGameObject_data.Get();
            *(__m128 *)&cell.pos = *(__m128 *)&position;
            world->GetCellData(&cell, 0, &local_44);
        }
        anim->SetFlaggedMeshValue(local_44);
    }
    UpdateDoorCollision(false);
}

// FUNCTION: 0x0074F900
void CCPlaceable::RaiseTrapTriggeredEvent(unsigned int objectId, void *position)
{
    UnstampTrapPatch();
    CScriptEvent *ev = new CScriptEvent();
    if (ev)
    {
        ev->type = ScriptConst::EVENT_TYPE_TRAP_TRIGGERED;
        ev->creator = CGameObject_data.Get();
        ev->SetObject(0, objectId);
        ev->SetVector(0, (Math::Vector4f *)position);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10,
                                                    ev);
    }
}

// FUNCTION: 0x0074F9D0
void CCPlaceable::ForScript_SetPlaceableState(int param_1, int param_2)
{
    if (stateTable != 0 && (state != (unsigned short)param_1 || param_2 != 0))
    {
        if (baseType == ScriptConst::PLACEABLE_TYPE_DOOR)
            doorMoving = 1;
        unsigned int animId = stateTable->GetTransitionAnimation(state, (unsigned short)param_1);
        unsigned int animId_00 = stateTable->GetTransitionAnimation((unsigned short)param_1, 0xffff);
        if (param_2 == 0)
        {
            if (animId != 0)
            {
                Play(animId, 1.0f, -1.0f, 1);
                if (IsAnimationLooping(animId) == 0)
                    stateAnimationPlaying = 1;
                else if (stateAnimationPlaying != 0)
                    stateAnimationPlaying = 0;
            }
            if (animId_00 != 0)
                SetNextAnimation(animId_00);
        }
        else
        {
            if (animId_00 != 0)
                Play(animId_00, 1.0f, -2.0f, 1);
            if (health <= 0 && IsRemovedWhenDead())
                ForScript_DestroyObject(0);
        }
        if (roomId1 != -1 || roomId2 != -1)
        {
            CCArea *area = GetArea();
            if (area != 0)
                area->roomsSeenDirty = 1;
        }
        unsigned short oldState = state;
        state = (unsigned short)((int)(unsigned short)param_1 < stateTable->stateCount ? param_1 : 0);
        ApplyWalkPatch(oldState, 1);
        CCArea *a2 = Area();
        if (a2 != 0)
        {
            UpdateDoorCollision(false);
            ApplyWalkPatch(state, 0);
            if (param_2 == 0)
                a2->VisitCreatures_NoOp();
        }
        unsigned short act0 = stateTable->GetAction(state, 0);
        unsigned short act1 = stateTable->GetAction(state, 1);
        if (act0 == ScriptConst::PLACEABLE_ACTION_INVALID && act1 == ScriptConst::PLACEABLE_ACTION_INVALID)
            SetObjectInteractive(0);
        RefreshActionLabels(true);
    }
}

// FUNCTION: 0x0074FBC0
void CCPlaceable::SnapToCurrentState()
{
    ForScript_SetPlaceableState(state, 1);
}

// From src/Game/0x0074FBD0_CCPlaceable_ForScript_SetTrapDetected.cpp
// FUNCTION: 0x0074FBD0
void CCPlaceable::ForScript_SetTrapDetected(int value, bool flag)
{
    if (flag || trapDetected != value)
    {
        trapDetected = value;
        CCObject::UpdateGlow();
        if (value != 0)
        {
            StampTrapPatch();
            return;
        }
        UnstampTrapPatch();
    }
}

// FUNCTION: 0x0074FC10
void CCPlaceable::ForScript_SetPlaceableActionResult(unsigned int param_1, bool param_2, bool param_3)
{
    if (stateTable != 0 && param_2)
    {
        unsigned int r = stateTable->GetActionResult(state, param_1, param_3);
        if ((unsigned short)r != 0xffff)
        {
            ForScript_SetPlaceableState(r, 0);
        }
    }
    action = ScriptConst::PLACEABLE_ACTION_INVALID;
}

// FUNCTION: 0x0074FC60
void CCPlaceable::OnItemRemoved(void *item)
{
    ItemPossessor::OnItemRemoved(item);
    inventory.NotifyObservers();
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        unsigned int itemId = static_cast<CCItem *>(item)->CGameObject_data.Get();
        party->ForgetStoredItem(itemId);
    }
    HandleEmptiedContainer();
}

template <class T> static __forceinline bool CallVectorEmpty(const std::vector<T> *v)
{
    __pragma(inline_depth(0)) bool b = v->empty();
    __pragma(inline_depth()) return b;
}

// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage(const AcquireItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item)
    {
        ItemLocation *holder = item->location;
        InventoryFlagRestore restore(0x400);
        ItemMove result = MoveItemIn(item);
        if (!result.success && !CallVectorEmpty(reinterpret_cast<std::vector<void *> *>(&result.displaced)))
            result.MoveItemsTo(holder);
        return true;
    }
    return false;
}

// From src/Game/0x0074FDB0_CCPlaceable_RegisterHandler_AcquireItemMessage.cpp
// FUNCTION: 0x0074FDB0
void CCPlaceable::RegisterHandler_AcquireItemMessage()
{
    AcquireItemHandler *h = (AcquireItemHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->AcquireItemHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}

// FUNCTION: 0x0074FE30
int CCPlaceable::LoadFromStruct(void *input)
{
    void *gffStruct;
    if (*(int *)input != 0)
    {
        Gff4::BlockRef *g = (Gff4::BlockRef *)input;
        spawnHandled = 1;
        state = g->GetUInt16(Gff4::FieldId::SavegameAreaPlaceableState, (short *)&state);
        CCObject::LoadFromStruct(g);
        gffStruct = (void *)GetMaxHealth();
        SetMaxHealth(g->GetRawDword(Gff4::FieldId::SavegameObjectMaxHealth, (unsigned int *)&gffStruct));
        gffStruct = (void *)GetHealth();
        SetCurrentHealth(g->GetRawDword(Gff4::FieldId::SavegameObjectHealth, (unsigned int *)&gffStruct), 1);
        *(unsigned char *)&gffStruct = interactive;
        CCObject::SetObjectInteractive(
            g->GetUInt8(Gff4::FieldId::SavegameAreaPlaceableUseable, (unsigned char *)&gffStruct) != 0);
        *(unsigned char *)&gffStruct = isBodyBag != 0;
        SetIsBodyBag(g->GetUInt8(Gff4::FieldId::SavegameIsBodybag, (unsigned char *)&gffStruct));
        gffStruct = (void *)lootableObjectId;
        lootableObjectId = g->GetRawDword(Gff4::FieldId::SavegameLootableObjectID, (unsigned int *)&gffStruct);
        if (g->HasField(Gff4::FieldId::SavegameObjectRank))
            treasureRank = g->GetRawDword(Gff4::FieldId::SavegameObjectRank, (unsigned int *)&treasureRank);
        if (g->HasField(Gff4::FieldId::SavegameObjectPickLock))
            pickLock = g->GetRawDword(Gff4::FieldId::SavegameObjectPickLock, (unsigned int *)&pickLock);
        if (g->HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
            treasureCategory =
                g->GetRawDword(Gff4::FieldId::SavegameObjectTreasureGroup, (unsigned int *)&treasureCategory);
        if (g->HasField(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType))
            bodyBagAppearanceType = g->GetUInt16(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType,
                                                 (short *)&bodyBagAppearanceType);
        if (g->HasField(Gff4::FieldId::SavegameIsPlotGiver))
        {
            *(unsigned char *)&gffStruct = isPlotGiver;
            SetPlotGiver(g->GetUInt8(Gff4::FieldId::SavegameIsPlotGiver, (unsigned char *)&gffStruct) != 0);
        }
        if (g->HasField(Gff4::FieldId::SavegameObjectTrapDetected))
        {
            *(unsigned char *)&gffStruct = (unsigned char)trapDetected;
            trapDetected = g->GetUInt8(Gff4::FieldId::SavegameObjectTrapDetected, (unsigned char *)&gffStruct);
        }
        if (g->HasField(Gff4::FieldId::SavegameObjectDCDetectCheck))
            trapDetection = g->GetRawDword(Gff4::FieldId::SavegameObjectDCDetectCheck, (unsigned int *)&trapDetection);
        if (g->HasField(Gff4::FieldId::SavegameObjectDCDisarmCheck))
            trapDisarm = g->GetRawDword(Gff4::FieldId::SavegameObjectDCDisarmCheck, (unsigned int *)&trapDisarm);
        unsigned char keep = interactive;
        ((ItemRepository *)*inventory.GetValueAddress())->LoadItemList(g, Gff4::FieldId::SavegameItems);
        interactive = keep;
        return 1;
    }
    spawnHandled = 0;
    return 0;
}

// Folded with FixedArray<unsigned int>::Resize (0x007CB2F0).
template <> inline __declspec(noinline) void FixedArray<void *>::Resize(unsigned int count)
{
    if (count > 0)
    {
        void **dst = new void *[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

// FUNCTION: 0x007500D0
void CCPlaceable::RestoreState()
{
    ForScript_SetTrapDetected(trapDetected, 1);
}

// FUNCTION: 0x007500E0
bool CCPlaceable::LoadWalkPatches(CResGFF *gff, void *ref)
{
    int success = 0;
    unsigned int appearanceId = gff->ReadFieldDWORD(ref, (char *)"Appearance", &success, 0);
    ECBase::ECString name;
    C2DASource *table = g_rules->gdaStore->FindTable(0x5d);
    if (GetWalkPatchModelName(table, appearance, &name))
    {
        ECBase::ECString filename;
        ECBase::ECString::Format(&filename, L"%ls_%ld.pwk", name.c_str(), appearanceId);
        resources = Resources::Find(filename, DAT_00AF046C);
        if (resources.resource)
        {
            unsigned int sz = resources.Size();
            unsigned int viewStorage[2];
            Gff4::ImageView &view = *(Gff4::ImageView *)viewStorage;
            view.data = resources.Data();
            view.size = sz;
            if (view.data && sz > 0x1c && ((unsigned int *)view.data)[0] == 0x20464647 &&
                ((unsigned int *)view.data)[1] == 0x302e3456)
            {
                Gff4::StructReader sr;
                view.GetRootStructReader(&sr);
                Gff4::ListReader lr;
                sr.ReadListById(&lr, Gff4::FieldId::EnvAreaRoomList);
                unsigned int n = lr.first ? *lr.first : 0;
                walkPatches.Resize(n);
                for (unsigned int i = 0; i < n; ++i)
                {
                    Gff4::StructReader raw = lr.GetStructElement(i);
                    Gff4::StructReader &el = (Gff4::StructReader &)raw;
                    WalkPatchSlot(walkPatches, i) = (unsigned int)new Pathfinding::AreaGridEntry(
                        *(Pathfinding::AreaGridBounds *)&el, false, (void *)filename.c_str());
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00750370
int CCPlaceable::ReadFields(CResGFF *gff, unsigned int *h, unsigned int flags)
{
    int ok;
    CCObject::ReadFields(gff, h, flags);
    ECBase::ECString label;
    ECBase::ECString::Format(&label, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
    vf70(label.c_str());
    autoRemoveKey = ReadByte(gff, h, "AutoRemoveKey", &ok, autoRemoveKey);
    SetCurrentHealth(gff->ReadFieldSHORT(h, (char *)"Health", &ok, (short)GetHealth()), 1);
    SetMaxHealth(gff->ReadFieldSHORT(h, (char *)"MaxHealth", &ok, (short)GetMaxHealth()));
    keyName = gff->ReadFieldCExoString(h, "KeyName", &ok, keyName);
    AssignLocString(locPopupText, gff->ReadFieldCExoLocString(h, (char *)"LocPopupText", &ok, locPopupText));
    trapDisarmable = ReadByte(gff, h, "TrapDisarmable", &ok, trapDisarmable);
    trapDetectable = ReadByte(gff, h, "TrapDetectable", &ok, trapDetectable);
    trapDisarm = ReadInt(gff, h, "TrapDisarm", &ok, trapDisarm);
    trapDetection = ReadInt(gff, h, "TrapDetection", &ok, trapDetection);
    trapFlag = ReadByte(gff, h, "TrapFlag", &ok, trapFlag);
    trapOneShot = ReadByte(gff, h, "TrapOneShot", &ok, trapOneShot);
    trapType = ReadByte(gff, h, "TrapType", &ok, trapType);
    trapCreator = ReadDword(gff, h, "TrapCreator", &ok, trapCreator);
    SetIsBodyBag(ReadByte(gff, h, "IsBodyBag", &ok, isBodyBag));
    lootableObjectId = ReadDword(gff, h, "LootableObjectId", &ok, lootableObjectId);
    state = ReadIntValue(gff, h, "InitialState", &ok, state);
    SetObjectInteractive(ReadByte(gff, h, "Useable", &ok, interactive) != 0);
    unsigned int staticValue = ReadByte(gff, h, "Static", &ok, isStatic);
    if (noObjectId == 1)
        staticValue = 0;
    isStatic = staticValue;
    if (staticValue == 1)
        ForScript_SetPlot(true);
    reinterpret_cast<CResRef &>(artMode).CopyLowered(reinterpret_cast<const CResRef &>(
        gff->ReadFieldCResRef(h, (char *)"ArtMode", &ok, reinterpret_cast<const CResRef &>(ResRef(artMode)))));
    appearance = (unsigned short)ReadDword(gff, h, "Appearance", &ok, appearance);
    pickLock = ReadInt(gff, h, "PickLock", &ok, pickLock);
    keyRequired = ReadByte(gff, h, "KeyRequired", &ok, keyRequired);
    dieWhenEmpty = ReadByte(gff, h, "DieWhenEmpty", &ok, dieWhenEmpty);
    if (dieWhenEmpty)
        cannotAddItems = 1;
    ReadByte(gff, h, "GroundPile", &ok, groundPile);
    groundPile = 1;
    int value;
    C2DASource *data = g_rules->gdaStore->FindTable(0x5d);
    if (ReadTableInt(data, appearance, 0x5010edc3, value))
        baseType = (unsigned char)value;
    float rate = 0.0f;
    data = g_rules->gdaStore->FindTable(0x5d);
    if (ReadTableFloat(data, appearance, 0x5f75a070, rate))
        turnRate = rate;
    ECBase::ECString table;
    data = g_rules->gdaStore->FindTable(0x5d);
    if (ReadTableString(data, appearance, 0x9a320a51, table) && table.size() > 0)
        stateTable = AcquireStateTableByName(g_rules->placeableStateTableCache, table);
    if (!walkPatches.count)
        LoadWalkPatches(gff, h);
    if ((flags & 9) != 9 && inventory.Get())
    {
        unsigned char saved = interactive;
        (*inventory.GetValueAddress())->LoadItemsFromTemplate(gff, (int)h);
        interactive = saved;
    }
    treasureRank = ReadInt(gff, h, "Rank", &ok, treasureRank);
    treasureCategory = ReadInt(gff, h, "TreasureCategory", &ok, treasureCategory);
    roomId1 = gff->ReadFieldINT(h, (char *)"RoomID1", &ok, roomId1);
    roomId2 = gff->ReadFieldINT(h, (char *)"RoomID2", &ok, roomId2);
    return 1;
}

// From src/Game/0x00750A60_CCPlaceable_RemoveFromArea.cpp
// FUNCTION: 0x00750A60
void CCPlaceable::RemoveFromArea()
{
    CCArea *area = Area();
    if (area != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (area->trapIds.VectorContains(id) == true)
        {
            id = CGameObject_data.Get();
            area->trapIds.RemoveValue(id);
        }
        ApplyWalkPatch(state, 1);
        area->RemoveFromStaticObjectList(CGameObject_data.Get());
    }
    CCObject::RemoveFromArea();
}

bool CCObject::IsPickable()
{
    union {
        unsigned char raw;
        bool flag;
    } v;
    v.raw = interactive;
    return v.flag;
}

bool CCObject::IsUsableNow()
{
    union {
        unsigned char raw;
        bool flag;
    } v;
    v.raw = interactive;
    return v.flag;
}

bool CCObject::InMeleeReach(CCCreature *, Math::Vector4f *)
{
    return true;
}

short CCObject::GetAction(unsigned int)
{
    return 0;
}

void CCObject::PlayImpactSound(int, int)
{
}

void CCObject::SetCurrentHealth(int, int)
{
}

void CCObject::SetMaxHealth(int)
{
}

// FUNCTION: 0x00750AE0
void CCPlaceable::RegisterMessageHandlers()
{
    CCPlaceable *self = (CCPlaceable *)MessageRegistry::Get();
    self->RegisterHandler_DisplayFloatyMessage();
    self = (CCPlaceable *)MessageRegistry::Get();
    self->RegisterHandler_InventoryClosedMessage();
    self = (CCPlaceable *)MessageRegistry::Get();
    self->RegisterHandler_AcquireItemMessage();
}

// FUNCTION: 0x00750B10
void CCPlaceable::SetLocation(CCArea *area, void *position, int flag)
{
    if (area != 0)
    {
        int handled = spawnHandled;
        if (handled == 0 && IsEventEnabled(ScriptConst::EVENT_TYPE_SPAWN) == 1)
        {
            CScriptEvent *a6 = new CScriptEvent();
            a6->type = ScriptConst::EVENT_TYPE_SPAWN;
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(),
                                                        10, a6);
        }
        spawnHandled = 1;
        unsigned int uVar6 = CGameObject_data.Get();
        area->AddToStaticObjectList(uVar6);
        if (stateTable != 0)
        {
            int i = 0;
            for (; i < stateTable->stateCount; i++)
            {
                uVar6 = stateTable->GetBlockVis(i);
                if (uVar6 != 0)
                {
                    if ((roomId1 != -1 || roomId2 != -1) && roomId1 != roomId2)
                    {
                        area->RegisterDoorBetweenRooms(CGameObject_data.Get(), roomId1, roomId2);
                        usesOwnRoom = 0;
                        AnimBase *pCVar1 = GetAnimation();
                        if (pCVar1 != 0)
                        {
                            Graphics::IBaseObject *piVar2 = pCVar1->modelLods->currentModel;
                            if (piVar2 != 0)
                            {
                                piVar2->SetFlagBits(0x100000);
                                piVar2->SetRoomIds(roomId1, roomId2);
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
    CCObject::SetLocation(area, position, flag);
    unsigned char uVar4 = (unsigned char)IsActive();
    if (uVar4 != 0)
    {
        ApplyWalkPatch(state, 0);
    }
    UpdateRoom();
}

// FUNCTION: 0x00750CE0
CCPlaceable::CCPlaceable(int id)
    : CCObject(DAT_00B59400, id), ItemPossessor(), isPlaceable(true), placeableName(LocString()),
      primaryAction(LocString()), secondaryAction(LocString()), inventory((ItemRepository *)0), walkPatches(0),
      positionList(0)
{
    loadFinished = 0;
    InitFields();
}

// FUNCTION: 0x00750EB0
inline Messages::ClassInfo *CCPlaceable::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00750EC0
void *Store::GetItemContainer()
{
    return static_cast<ItemPossessor *>(this);
}

void Store::RestoreState()
{
}

void Store::Update()
{
}

// FUNCTION: 0x00750ED0
inline bool CCPlaceable::IsPickable()
{
    return interactive != 0 && roomSeenState == 1;
}

// FUNCTION: 0x00750EF0
inline int *CCPlaceable::GetLocString_0x590()
{
    return (int *)&locString590;
}

// FUNCTION: 0x00750F00
inline void CCPlaceable::SetLocString_0x590(void *record)
{
    unsigned char *r = (unsigned char *)record;
    locString590.resolved = *(unsigned char *)record;
    locString590.stringId = *(int *)(r + 4);
    locString590.text = *(ECBase::ECString *)(r + 8);
    locString590.tlkFlag = *(r + 0x24);
    locString590.hasText = *(r + 0x25);
    locString590.isLiteral = *(r + 0x26);
}

// FUNCTION: 0x00750F50
inline int CCPlaceable::GetHealth()
{
    return health;
}

// FUNCTION: 0x00750F60
inline int CCPlaceable::GetMaxHealth()
{
    return maxHealth;
}

// FUNCTION: 0x00750F70
inline void CCPlaceable::SetMaxHealth(int value)
{
    maxHealth = value;
}

// FUNCTION: 0x00750F80
inline float CCPlaceable::GetHeight(bool unused)
{
    return height;
}

// FUNCTION: 0x00750F90
inline bool CCPlaceable::IsUsableNow()
{
    return (stateAnimationPlaying == 0) & interactive;
}

// ItemPossessor's slot 5: the body the exe shares at 0x007EBCF0 (Store's).
unsigned int CCPlaceable::GetOwnerId()
{
    return CGameObject_data.Get();
}

// FUNCTION: 0x00750FD0 FixedArray<void *>::Copy
// FUNCTION: 0x00751040 FixedArray<void *>::FixedArray

// FUNCTION: 0x007510D0
inline ItemLocation *CCPlaceable::GetItemLocation()
{
    return inventory.Get();
}

// FUNCTION: 0x007510E0
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const ECBase::ECString &)
{
}

// FUNCTION: 0x00751110 SmartData::Attribute<ItemRepository *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// Note: 0x00751140 CCPlaceable::RegisterClass stays standalone in
// src/Game/0x00751140_CCPlaceable_RegisterClass.cpp because
// SmartObject::RegisterClass is declared `virtual int` across the repo
// (preventing the void tail-call to RegisterMessageHandlers) and
// StaticClassInfo in this TU omits `mov ecx, esi`.

// From src/Game/0x00751140_CCPlaceable_RegisterClass.cpp

// FUNCTION: 0x00751140
inline void CCPlaceable::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCPlaceable::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00751160
CCPlaceable::~CCPlaceable()
{
    SetPlotGiver(false);
    g_clientExoApp->aiMaster->ClearAILevel(this);
    bool same = GetNamedTokenObject(L"Container") == static_cast<SmartData::SmartObject *>(this);
    if (same)
    {
        {
            HideFullScreenGUIMessage msg;
            void *gui = g_clientExoApp->guiSystem;
            Messages::Send(&msg, static_cast<Messages::MessageReceiver *>(gui));
        }
        ClearNamedTokenObject(L"Container");
    }
    reinterpret_cast<FixedArray<Pathfinding::AreaGridEntry *> *>(&walkPatches)->DeleteElements();
    CCModule *m = g_clientExoApp->GetModule();
    if (m)
        m->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    if (GetArea())
        RemoveFromArea();
    ReleaseAnimationState();
    g_clientExoApp->clientAIMaster->UnregisterObject(this);
    ItemLocation *item = inventory.Get();
    if (item)
        delete item;
    inventory.Set(0);
    positionList.DeleteAll(true);
}

// FUNCTION: 0x00751410
void CCPlaceable::OnAnimEventProjectileLoad()
{
    int found = 0;
    unsigned int baseItem;
    int iVar7 = 0;
    baseItem = 0;

    if (inventory.Get() != 0)
    {
        {
            ItemIteratorHandle it((ItemLocation *)inventory.Get());
            while (IteratorValid(it))
            {
                CCItem *item = (CCItem *)IteratorCurrent(it);
                if (item != 0)
                {
                    g_rules->GetInt(6, item->GetBaseItem(), 0x15032bb, &found);
                    if (found != 0)
                    {
                        unsigned int keyStorage[2] = {0, 10};
                        ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
                        iVar7 = item->scriptVariables.ForScript_GetLocalInt(&key);
                        baseItem = item->GetBaseItem();
                        break;
                    }
                }
                IteratorNext(it);
            }
        }
        if (found != 0)
        {
            CProjectile *__restrict projectile = g_clientExoApp->projectileManager->NewProjectile();
            unsigned int a = CGameObject_data.Get();
            projectile->casterId = a;
            projectile->projectileRow = found;
            projectile->ammoBaseItem = baseItem;
            projectile->attachedVfxRow = iVar7;
            unsigned int projectileId = projectile->CGameObject_data.Get();
            std::list<unsigned int> *q = GetProjectileQueue();
            q->push_back(projectileId);
            CProjectileManager *mgr = g_clientExoApp->projectileManager;
            CCArea *area = GetArea();
            mgr->AddProjectile(projectile, area);
        }
    }
}

// The script variable buckets are copied through the element copy constructor
// (eh vector copy constructor iterator), out of line here.
// FUNCTION: 0x007515D0
CCObject::CCObject(const CCObject &o)
    : CGameObject(o), SmartData::SmartObject(o), SEffectsHolder(o), tagAttribute(o.tagAttribute),
      worldPositionX(o.worldPositionX), worldPositionY(o.worldPositionY), worldOrientationY(o.worldOrientationY),
      tagText(o.tagText), nameAttribute(o.nameAttribute), attachedIds(o.attachedIds), attachedToId(o.attachedToId),
      placementRotation((CopyXYZ(position, o.position), CopyXYZ(orientation, o.orientation), o.placementRotation)),
      roomId(o.roomId), animBase(o.animBase), effectList(o.effectList), projectileQueue(o.projectileQueue),
      reserved160(o.reserved160), visualStateLocked(o.visualStateLocked),
      animationRequestsOnce(o.animationRequestsOnce), animationRequestsLooping(o.animationRequestsLooping),
      reserved188(o.reserved188), visibilityState(o.visibilityState), visibilityTarget(o.visibilityTarget),
      fadeValue(o.fadeValue), appliedFadeValue(o.appliedFadeValue), fadeScale(o.fadeScale),
      appliedFadeScale(o.appliedFadeScale), reserved1A0(o.reserved1A0), fadeFlag(o.fadeFlag),
      appliedFadeFlag(o.appliedFadeFlag), reserved1A8(o.reserved1A8), visible(o.visible),
      groundHeight((CopyXYZ(groundVector, o.groundVector), o.groundHeight)), groundCacheValid(o.groundCacheValid),
      visibilityLock(o.visibilityLock), wsA(o.wsA), wsB(o.wsB), wsC(o.wsC), wsD(o.wsD), shownInRoom(o.shownInRoom),
      notHeldByCutscene(o.notHeldByCutscene), sceneControlled(o.sceneControlled), lodClass(o.lodClass),
      lodCost(o.lodCost), reserved248(o.reserved248), reserved24C(o.reserved24C), unusedFlag250(o.unusedFlag250),
      areaId(o.areaId), animBaseCreated(o.animBaseCreated), isPlotDestination(o.isPlotDestination),
      isPlotGiver(o.isPlotGiver), mapNoteVisibleAttribute(o.mapNoteVisibleAttribute),
      eventScriptName(o.eventScriptName), eventScriptSet(o.eventScriptSet), disabledEvents(o.disabledEvents),
      eventListeners(o.eventListeners), currentScriptEvent(o.currentScriptEvent), redirectedEvent(o.redirectedEvent),
      aiLevel(o.aiLevel), aiLevelLock(o.aiLevelLock), objectTimer(o.objectTimer), destroyable(o.destroyable),
      destroyRequested(o.destroyRequested), immortal(o.immortal), plot(o.plot), active(o.active),
      alwaysVisible(o.alwaysVisible), previousCommand(o.previousCommand), commandQueue(o.commandQueue),
      currentActionQueue(o.currentActionQueue), scriptVariables(o.scriptVariables),
      lastHostileActor(o.lastHostileActor), reactionOverrideSet(o.reactionOverrideSet),
      reactionOverrideValue(o.reactionOverrideValue), groupId(o.groupId), teamId(o.teamId),
      originalTeamId(o.originalTeamId), interactionRadius(o.interactionRadius), animPlayFlag(o.animPlayFlag),
      commandResult(o.commandResult), resRef(o.resRef), room(o.room), manualPlacement(o.manualPlacement),
      deactivationPending(o.deactivationPending), savedUnavailableLodLevels(o.savedUnavailableLodLevels),
      savedModelLodLevel(o.savedModelLodLevel), interactive(o.interactive), highlighted(o.highlighted),
      areaTargetHighlight(o.areaTargetHighlight), mouseOver(o.mouseOver), dragSelectHighlight(o.dragSelectHighlight),
      registeredInWorld(o.registeredInWorld)
{
}

namespace
{
struct SaveTemplate : Gff4::Template
{
    SaveTemplate(unsigned int i) : Gff4::Template(i)
    {
    }
    void AddField(unsigned int id, unsigned int word)
    {
        Gff4::Template::AddField(id, Gff4::FieldType(word));
    }
};

} // namespace

// FUNCTION: 0x00751C30
unsigned int CCPlaceable::BuildSaveTemplate(void *registry)
{
    SaveTemplate local(0x31434c50);
    CCObject::SaveSchema_IdTagPosition(&local, (int)registry);
    CCObject::SaveSchema_TemplateResRef(&local, (int)registry);
    CCObject::SaveSchema_Orientation(&local, (int)registry);
    CCObject::SaveSchema_Active(&local, (int)registry);
    CCObject::SaveSchema_Immortal(&local, (int)registry);
    CCObject::SaveSchema_Plot(&local, (int)registry);
    CCObject::SaveSchema_IsPlotGiver(&local, (int)registry);
    SaveSchema::AddObjectEventScriptField(&local, registry);
    SaveSchema::AddCommandListAndActionQueueFields(&local, registry);
    CCObject::SaveSchema_ScriptVarTable(&local, (int)registry);
    CCObject::SaveSchema_EffectList(&local, registry);
    SaveSchema::AddObjectNameField(&local, registry);
    CCObject::SaveSchema_InteractionRadius(&local, (int)registry);
    local.AddField(Gff4::FieldId::SavegameObjectHealth, 5);
    local.AddField(Gff4::FieldId::SavegameObjectMaxHealth, 5);
    local.AddField(Gff4::FieldId::SavegameAreaPlaceableState, 2);
    local.AddField(Gff4::FieldId::SavegameAreaPlaceableUseable, 0);
    local.AddField(Gff4::FieldId::SavegameIsBodybag, 0);
    local.AddField(Gff4::FieldId::SavegameLootableObjectID, 4);
    local.AddField(Gff4::FieldId::SavegameObjectRank, 5);
    local.AddField(Gff4::FieldId::SavegameObjectPickLock, 5);
    local.AddField(Gff4::FieldId::SavegameObjectTreasureGroup, 5);
    ListItemLocation::AddSaveFieldsToSchema(&local, (unsigned int)registry, Gff4::FieldId::SavegameItems);
    local.AddField(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType, 2);
    local.AddField(Gff4::FieldId::SavegameTeamID, 5);
    local.AddField(Gff4::FieldId::SavegameObjectTrapDetected, 0);
    local.AddField(Gff4::FieldId::SavegameObjectDCDetectCheck, 5);
    local.AddField(Gff4::FieldId::SavegameObjectDCDisarmCheck, 5);
    Gff4::RootedFile *rf = (Gff4::RootedFile *)registry;
    unsigned int r = rf->AddTemplate(&local);
    return r;
}

// A use point in world space: the homogeneous point divided by its w (w itself left unset).
struct ProjectedPoint : Math::Vector4f
{
    __forceinline explicit ProjectedPoint(const Math::Vector4f &p)
    {
        float r;
        if (p.w != 0.0f)
            r = 1.0f / p.w;
        else
            r = 1.0f;
        x = r * p.x;
        y = r * p.y;
        z = r * p.z;
    }
};

// FUNCTION: 0x00751EA0
void CCPlaceable::CollectNodePoints()
{
    AnimBase *anim = GetAnimation();
    if (anim == 0)
        return;
    AnimModelLods *holder = anim->modelLods;
    if (holder->currentModel == 0)
        return;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    int n = (int)holder->currentModel->GetUsePointCount();
    int i = 0;
    if (n > 0)
    {
        do
        {
            GraphicsStructures::ObjectNode *pt = anim->modelLods->currentModel->GetUsePointNode(i);
            pt->UpdateAndGetWorldTranslation(&v.x);
            positionList.push_back(new ProjectedPoint(v));
            i++;
        } while (i < n);
    }
}

// FUNCTION: 0x00751FB0
void CCPlaceable::OnModelReady(int failed)
{
    if (failed == 0)
    {
        AnimBase *anim = GetAnimation();
        anim->SetPosition(&position);
        anim->SetOrientation(&placementRotation);
        ECBase::ECString name;
        C2DASource *table = g_rules->gdaStore->FindTable(0x5d);
        unsigned short row = appearance;
        table->GetStringByRowId(row, 0x70f463fa, &name);
        anim->AddTree(name, 5);
        ForScript_SetPlaceableState(state, 1);
        CollectNodePoints();
        SetActive(IsActive());
        height = GetModelTopHeight();
        loadFinished = 1;
    }
}

// FUNCTION: 0x007520E0
void CCPlaceable::OnModelReadyCallback(unsigned int objectId, int failed)
{
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(objectId);
    if (p != 0)
    {
        p->OnModelReady(failed);
    }
}

// FUNCTION: 0x00752110
CCPlaceable::CCPlaceable(const CCPlaceable &source)
    : CCObject(source), ItemPossessor(source), isPlaceable(source.isPlaceable), placeableName(source.placeableName),
      primaryAction(source.primaryAction), secondaryAction(source.secondaryAction), appearance(source.appearance),
      artMode(source.artMode), reservedResRef533(source.reservedResRef533), keyName(source.keyName),
      locString590(source.locString590), locPopupText(source.locPopupText), pickLock(source.pickLock),
      keyRequired(source.keyRequired), autoRemoveKey(source.autoRemoveKey), trapDetected(source.trapDetected),
      reserved5F0(source.reserved5F0), reserved5F4(source.reserved5F4), trapDisarmable(source.trapDisarmable),
      groundPile(source.groundPile), isBodyBag(source.isBodyBag), reserved604(source.reserved604),
      reserved608(source.reserved608), reserved60C(source.reserved60C), usesOwnRoom(source.usesOwnRoom),
      dieWhenEmpty(source.dieWhenEmpty), cannotAddItems(source.cannotAddItems), reserved61C(source.reserved61C),
      isStatic(source.isStatic), noObjectId(source.noObjectId), trapFlag(source.trapFlag),
      trapDetectable(source.trapDetectable), trapOneShot(source.trapOneShot), reserved634(source.reserved634),
      baseType(source.baseType), turnRate(source.turnRate), reserved640(source.reserved640),
      trapDetection(source.trapDetection), trapDisarm(source.trapDisarm), trapType(source.trapType),
      reserved650(source.reserved650), stateTable(source.stateTable), state(source.state),
      roomDarkness(source.roomDarkness), trapCreator(source.trapCreator), lootableObjectId(source.lootableObjectId),
      bodyBagAppearanceType(source.bodyBagAppearanceType), health(source.health), maxHealth(source.maxHealth),
      occlusionFactor(source.occlusionFactor), inventory(source.inventory), reserved688(source.reserved688),
      action(source.action), walkPatches(source.walkPatches), positionList(source.positionList),
      roomId1(source.roomId1), roomId2(source.roomId2), doorMoving(source.doorMoving), reserved6B4(source.reserved6B4),
      resources(source.resources), treasureRank(source.treasureRank), treasureCategory(source.treasureCategory),
      interactionMarker(source.interactionMarker), height(source.height),
      stateAnimationPlaying(source.stateAnimationPlaying), collisionEventRaised(source.collisionEventRaised),
      spawnHandled(source.spawnHandled), loadFinished(source.loadFinished), collisionMask(source.collisionMask),
      targetFacing(source.targetFacing), turning(source.turning), roomSeenState(source.roomSeenState)
{
}

// FUNCTION: 0x00752600
int CCPlaceable::LoadModel(void *param_1, void *param_2)
{
    CreateAnimBase(1);
    AnimBase *anim = GetAnimation();
    anim->modelActivatedCallbackArg = CGameObject_data.Get();
    anim->modelActivatedCallback = &CCPlaceable::OnModelReadyCallback;
    AnimModelLods *lods = anim->modelLods;
    Graphics::IBaseObject *cur = lods->currentModel;
    if (cur != 0)
    {
        if (((ECBase::ECString *)cur->GetModelName())->operator==(*(ECBase::ECString *)param_1))
        {
            return 1;
        }
        ReleaseAnimationState();
    }
    if (EclipseGame::Get()->f258 == 0)
    {
        SetSceneControlled(1);
        SetModelLodLevel(
            g_lodManager.BandOfObject((LodOwner *)this, g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING));
    }
    unsigned int g1 = CGameObject_data.Get();
    unsigned int g2 = CGameObject_data.Get();
    return anim->LoadModel(param_1, g2, (int)g1, 4, &position, &placementRotation, (int)param_2) != 0;
}

// FUNCTION: 0x007526F0
void CCPlaceable::InitBodyBagFromCreature(void *creature)
{
    int body = isBodyBag;
    if (body != 0)
    {
        HandleEmptiedContainer();
        if (destroyRequested == 0)
        {
            ECBase::ECString name;
            Quat4 q;
            GetBodyBagModelName(&name, creature);
            SetIsBodyBag(0);
            LoadModel(&name, 0);
            CCArea *area = ((CCObject *)creature)->GetArea();
            void *scene = area->scene;
            AddToScene(scene);
            GetAnimation()->SetOrientation(((CCObject *)creature)->GetAnimation()->GetOrientation(&q));
            CCArea *a = GetArea();
            if (a != 0)
            {
                q.v[0] = position.x;
                q.v[1] = position.y;
                q.v[2] = position.z;
                q.v[2] = a->GroundHeight(&q, 0, 0);
                CCObject::SetPosition((Math::Vector4f *)&q, false);
            }
        }
    }
}

// FUNCTION: 0x00752850
CCPlaceable *CCPlaceable::Clone()
{
    return new CCPlaceable(*this);
}

// FUNCTION: 0x007528C0 CCPlaceable::Clone

// FUNCTION: 0x007528D0
void CCPlaceable::FinishLoad(unsigned int param_1)
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x5d);
    if (table != 0)
    {
        table->GetFloatByRowId(GetPlaceableAppearance(this), 0x913e3094, &occlusionFactor);
    }
    LocString *src = nameAttribute.GetValueAddress();
    LocString *dst = placeableName.GetValueAddress();
    dst->resolved = src->resolved;
    dst->stringId = src->stringId;
    dst->text = src->text;
    dst->tlkFlag = src->tlkFlag;
    dst->hasText = src->hasText;
    dst->isLiteral = src->isLiteral;
    placeableName.NotifyObservers();
    RefreshActionLabels(true);
    int v = (int)CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, v);
    bool cStack49 = false;
    if (isBodyBag == 0)
    {
        ECBase::ECString s34;
        if (GetPlaceableLootableObjectId(this) != 0xffffffff)
        {
            GetBodyBagModelName(&s34, 0);
        }
        else
        {
            g_rules->GetString(0x5d, GetPlaceableAppearance(this), 0xfd8403d5, &s34);
        }
        if (s34.size() != 0)
        {
            if (LoadModelByRef(this, s34.c_str(), param_1) == 0)
            {
            }
            else
            {
                cStack49 = true;
            }
        }
    }
    if (!cStack49)
    {
        ForScript_SetPlaceableState(state, 1);
        SEffectsHolder *fx = this;
        SetActive(fx->IsActive());
        height = GetModelTopHeight();
        loadFinished = 1;
    }
    if (ShouldShowInteractiveEffect())
    {
        CCObject::AddInteractiveEffect();
    }
    else
    {
        CCObject::RemoveInteractiveEffect();
    }
    vf64();
}

// FUNCTION: 0x00AD2230 `dynamic initializer for 'DAT_00c36eb8''
// FUNCTION: 0x00AD7A40 `dynamic atexit destructor for 'DAT_00c36eb8''
MapWithDescriptor DAT_00c36eb8((LocString()));
// FUNCTION: 0x00AD2260 `dynamic initializer for 'DAT_00c36ef0''
// FUNCTION: 0x00AD7A50 `dynamic atexit destructor for 'DAT_00c36ef0''
MapWithDescriptor DAT_00c36ef0((LocString()));
// FUNCTION: 0x00AD2290 `dynamic initializer for 'DAT_00c36f28''
// FUNCTION: 0x00AD7A60 `dynamic atexit destructor for 'DAT_00c36f28''
MapWithDescriptor DAT_00c36f28((LocString()));
// FUNCTION: 0x00AD22C0 `dynamic initializer for 'DAT_00c36f60''
// FUNCTION: 0x00AD7A70 `dynamic atexit destructor for 'DAT_00c36f60''
MapWithDescriptor DAT_00c36f60((LocString()));

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ItemRepository>::IsValid()
{
    return index >= 0 && index < location->CountItems();
}
template <> void *PointerArrayMemberIteratorImpl<ItemRepository>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
} // namespace SmartData
