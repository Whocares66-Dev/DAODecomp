// The original translation unit of the object 0x0074BB10..0x00759FA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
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
#include "SmartData/Attribute.h"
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
#include "WideStringStream.h"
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
#include "TlkString.h"
#include "GUI/GUIManager.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "ECFileAccess/Aliases.h"
#include "ItemTemplate.h"
#include "MapWithDescriptor.h"
#include <limits>

// its element access is out of line (0x0074BF90, TemplateInstantiations.cpp)
template <> Math::Vector4f *FixedArray<Math::Vector4f>::At(unsigned int index) const;

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetText();

Messages::ClassInfo CCPlaceable::s_classInfo = {-1, 0};

Messages::ClassInfo CCItem::s_classInfo = {-1, 0};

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
template __declspec(noinline) bool std::vector<void *>::empty() const;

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

    return withinReach || creatureIsCloser || (Math::Vector4f::Distance(point, target) < 1.0e-6f);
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
};

__forceinline const wchar_t *StringChars(const ECBase::ECString &text)
{
    return text.c_str();
}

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

template __declspec(noinline)
WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long); // 0x00705A30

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
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;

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

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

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

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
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

extern const unsigned char DAT_00B593FD;

template <>
inline __declspec(noinline) ECBase::ECDynArray<SmartData::Attribute<int> > *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup>::GetValueAddress()
{
    return &this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned int> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetValueAddress()
{
    return &this->value;
}

// Defined in src/Data/Attribute.cpp; keeps VC8 from CSE-ing the two
// nameAttribute.GetValueAddress() calls in ReadFields.
template <> TlkString *SmartData::Attribute<TlkString>::GetValueAddress();

template <> inline __declspec(noinline) void std::vector<CCItem *>::push_back(CCItem *const &value)
{
    CCItem *saved = value;
    this->insert(this->end(), saved);
}

namespace
{
__forceinline void GetWearer(unsigned int id, CCCreature *&out)
{
    out = g_clientExoApp->GetCreatureById(id);
}

__forceinline bool HasRunes(ScriptVariableTable *table)
{
    if (!table)
        return false;
    int key[2] = {0, 13};
    return table->ForScript_GetLocalInt((const ScriptVariableKey *)key) != 0;
}

inline bool ItemMatchesWearer(CCItem *item, CCItem *self)
{
    return item->CGameObject_data.Get() == self->CGameObject_data.Get();
}

__forceinline float GetCreaturePropertyValue(CreatureProperties &props, unsigned int index)
{
    if (index < props.InlineSize() && *props.GetOrDefault(index) != 0)
        return (*props.GetProperty(index))->GetTotal();
    return 0.0f;
}

__forceinline void PushBackMatcher(EffectMatcherVector &matchers, EffectMatcher::Predicate fn, unsigned int id,
                                   bool flag)
{
    EffectMatcher m;
    m.fn = (void *)fn;
    m.arg = id;
    m.flag = flag;
    matchers.push_back(m);
}

__forceinline void AddSchemaField(Gff4::Template *schema, unsigned int id, int word)
{
    schema->AddField(id, Gff4::FieldType(word));
}

typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::NoMemberLookup> PropAttrOpaque;

typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup> RuneAttrOpaque;

__forceinline ECBase::ECDynArray<SmartData::Attribute<int> > *GetPropArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup> &attr)
{
    return reinterpret_cast<PropAttrOpaque *>(&attr)->GetValueAddress();
}

__forceinline ECBase::ECDynArray<unsigned int> *GetRuneArrayOpaque(
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> &attr)
{
    return reinterpret_cast<RuneAttrOpaque *>(&attr)->GetValueAddress();
}

__forceinline void PushBackInt(ECBase::ECDynArray<int> &v, const int &val)
{
    if (v.InlineSize() < v.capacity())
    {
        int *p = v.RawLast();
        *p = val;
        v.RawLastRef() = p + 1;
    }
    else
    {
        v.insert(v.end(), val);
    }
}

} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, RepairItemMessage, &CCItem::HandleMessage>
    RepairItemHandler;

template <> inline RepairItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_RepairItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, AttachRuneToItemMessage, &CCItem::HandleMessage>
    AttachRuneHandler;

template <> inline AttachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_AttachRuneToItemMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<CCItem, DetachRuneFromItemMessage, &CCItem::HandleMessage>
    DetachRuneHandler;

template <> inline DetachRuneHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&CCItem::HandleMessage_DetachRuneFromItemMessage);
}

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PropertyArray;

struct PropertyArrayReserve : PropertyArray
{
    void ReserveIfLarger(unsigned int count);
};

__forceinline unsigned ReadDword(Gff4::BlockRef *source, unsigned id, unsigned initial, unsigned &storage)
{
    storage = initial;
    return source->GetRawDword(id, &storage);
}

template <class U> __forceinline bool ReadByte(Gff4::BlockRef *source, unsigned id, unsigned initial, U &storage)
{
    storage.word = initial;
    storage.byte = source->GetUInt8(id, &storage.byte) != 0;
    return storage.flag;
}

__forceinline CResRef MakeResRef(const ECBase::ECString *name)
{
    return CResRef(*name);
}

__forceinline CCItem *CreateItemFromTemplate(const CResRef &rr, const ECBase::ECString &empty)
{
    return CCItem::CreateFromTemplate((void *)&rr, (void *)&empty);
}

using ECBase::ECString;

// The member-wise LocString copy the original inlines (not the implicit
// operator=, which would also copy the padding bytes).
static inline void AssignTemplateLocString(LocString &d, const LocString &s)
{
    d.resolved = s.resolved;
    d.stringId = s.stringId;
    d.text = s.text;
    d.tlkFlag = s.tlkFlag;
    d.hasText = s.hasText;
    d.isLiteral = s.isLiteral;
}

// FUNCTION: 0x00610060 ECBase::ECDynArray<unsigned int>::Resize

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
        if (!(magnitude > 0.000001f) || !(turnRate > 0.0f))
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
                if (!(unsigned char)Math::IsWithinTolerance(darkness, roomDarkness, 0.000001f))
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

// FUNCTION: 0x0074DFB0
int CCPlaceable::GetPatchUseSpot(const Vector4f *input, Vector4f *out, float radius, Vector4f *first, Vector4f *second,
                                 float *squaredRadius)
{
    Vector4f pos, center, scaled;
    Vector4f lowerLeft, upperRight;
    Vector4f direction;
    struct
    {
        Vector4f lowerRight, upperLeft;
    } otherCorners;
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

// FUNCTION: 0x0074FCC0
bool CCPlaceable::HandleMessage(const AcquireItemMessage &msg)
{
    CCItem *item = g_clientExoApp->GetItemById(msg.itemId);
    if (item)
    {
        ItemLocation *holder = item->location;
        InventoryFlagRestore restore(0x400);
        ItemMove result = MoveItemIn(item);
        if (!result.success && !reinterpret_cast<std::vector<void *> &>(result.displaced).empty())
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

// FUNCTION: 0x007500D0
void CCPlaceable::RestoreState()
{
    ForScript_SetTrapDetected(trapDetected, 1);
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
        ECBase::ECString::Format(&filename, L"%ls_%ld.pwk", StringChars(name), appearanceId);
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
                        *(Pathfinding::AreaGridBounds *)&el, false, (void *)StringChars(filename));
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
Messages::ClassInfo *CCPlaceable::GetClassInfo()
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
bool CCPlaceable::IsPickable()
{
    return interactive != 0 && roomSeenState == 1;
}

// FUNCTION: 0x00750EF0
int *CCPlaceable::GetLocString_0x590()
{
    return (int *)&locString590;
}

// FUNCTION: 0x00750F00
void CCPlaceable::SetLocString_0x590(void *record)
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
int CCPlaceable::GetHealth()
{
    return health;
}

// FUNCTION: 0x00750F60
int CCPlaceable::GetMaxHealth()
{
    return maxHealth;
}

// FUNCTION: 0x00750F70
void CCPlaceable::SetMaxHealth(int value)
{
    maxHealth = value;
}

// FUNCTION: 0x00750F80
float CCPlaceable::GetHeight(bool unused)
{
    return height;
}

// FUNCTION: 0x00750F90
bool CCPlaceable::IsUsableNow()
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
ItemLocation *CCPlaceable::GetItemLocation()
{
    return inventory.Get();
}

// Note: 0x00751140 CCPlaceable::RegisterClass stays standalone in
// src/Game/0x00751140_CCPlaceable_RegisterClass.cpp because
// SmartObject::RegisterClass is declared `virtual int` across the repo
// (preventing the void tail-call to RegisterMessageHandlers) and
// StaticClassInfo in this TU omits `mov ecx, esi`.

// From src/Game/0x00751140_CCPlaceable_RegisterClass.cpp

// FUNCTION: 0x00751140
void CCPlaceable::RegisterClass()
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

// FUNCTION: 0x00752B10
void CCItem::SetBaseItem(unsigned short baseItem)
{
    CItem::SetBaseItem(baseItem);
    this->vf64();
}

// FUNCTION: 0x00752B40
void CCItem::Update()
{
    unsigned __int64 t = Clock::Microseconds();
    objectTimer->Update();
    static_cast<SEffectsHolder *>(this)->UpdateEffects();
    StepCommands((int)t, (int)(t >> 32));
}

// FUNCTION: 0x00752B80
void CCItem::ReleaseAnimation()
{
    AnimBase *anim = (AnimBase *)GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}

// FUNCTION: 0x00752BA0
void CCItem::SetStackSize(int size)
{
    stackSize.Set(size);
    vf64();
}

// FUNCTION: 0x00752BD0
void CCItem::SetUnique(int unique)
{
    this->unique.Set(unique);
}

// FUNCTION: 0x00752BF0
void CCItem::SetIrremovable(bool value)
{
    irremovable.Set(value);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
}

// FUNCTION: 0x00752C30
void CCItem::SetIndestructible(bool value)
{
    indestructible.Set(value);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
}

// FUNCTION: 0x00752C70
int CCItem::GetBaseItemType()
{
    return baseItemType;
}

// FUNCTION: 0x00752C80
bool CCItem::GetShowMaterial()
{
    return showMaterial != 0;
}

// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    if (param_1 == 0)
    {
        ItemLocation::RemoveItemFromItsLocation(this, -1);
    }
    CCObject::ForScript_DestroyObject(param_1);
}

// FUNCTION: 0x00752CD0
bool CCItem::HandleMessage_RepairItemMessage(void *message)
{
    {
        GUI::GUIManager::Get()->PlayGUISound(0x4d, L"Click");
    }
    damaged.Set(0);
    return true;
}

// FUNCTION: 0x00752D60
bool CCItem::IsCurrentVfxProperty(int propertyId)
{
    return propertyId == currentVfxPropertyId;
}

// FUNCTION: 0x00752D80
void CCItem::SetAbilityId(unsigned int id)
{
    abilityId.Set(id);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
}

// FUNCTION: 0x00752DC0 CCItem::StaticClassInfo

// FUNCTION: 0x00752E20
void CCItem::SetDescription(LocString description)
{
    this->description.Set(description);
}

// FUNCTION: 0x00752E90
void CCItem::InitDefaults(int baseItem)
{
    vf68();
    static_cast<SmartData::SmartObject *>(this)->RegisterClass();
    static_cast<CItem *>(this)->SetBaseItem((unsigned short)baseItem);
    abilityId.Set(200000);
    if (location != 0)
    {
        location->ReAddItem(this);
    }
    vf64();
    recipeId.Set(0);
    infiniteStock.Set(false);
    droppable = 0;
    stealable = 0;
    materialType.Set(0);
    materialProgression.Set(0);
    location = 0;
    wearerId = 0xffffffff;
    reserved4AC = 0;
    defaultAmmo.Set(false);
    damaged.Set(0);
    unique.Set(0);
    newlyAcquired.Set(false);
    irremovable.Set(false);
    indestructible.Set(false);
    currentVfxPropertyId = 200000;
    currentVfxPower = 0;
    cost.Set(0);
    baseCost = 0;
    storeFlag.Set(0);
    bodyTintMaskOverride = 0;
    bodyTintOverride = 0;
    recipeId.Set(0);
    invSubgroup = 0;
}

// FUNCTION: 0x00753030
CCArea *CCItem::GetArea()
{
    CCArea *area = 0;
    if (location != 0)
    {
        CCObject *obj = g_clientExoApp->GetObjectById(location->ownerId);
        if (obj != 0)
        {
            area = obj->GetArea();
        }
    }
    return area;
}

// FUNCTION: 0x00753070
int CCItem::GetMaxStackSize()
{
    int local = 0;
    g_rules->GetInt(6, baseItemRow, 0x39974122, &local);
    return local;
}

// FUNCTION: 0x007530A0
unsigned int CCItem::GetStatColumnHash(int statId)
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x6d);
    unsigned int result = 0;
    if (table != 0)
    {
        ECBase::ECString s;
        table->GetStringByRowId(statId, 0xb49ca166, &s);
        result = ((ECBase::ECString *)&s)->ToLowerAscii().Crc32();
    }
    return result;
}

// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        table->GetIntByRowId(baseItemRow, 0xec2488dc, &result);
    }
    return result;
}

// FUNCTION: 0x007531C0
int CCItem::GetRequirementCount()
{
    int count = 0;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(6);
    if (table)
    {
        int firstProperty = 0;
        table->GetIntByRowId(GetBaseItem(), 0x4f10f824, &firstProperty);
        if (firstProperty)
        {
            ++count;
            int secondProperty = 0;
            table->GetIntByRowId(GetBaseItem(), 0x643dabe7, &secondProperty);
            if (secondProperty)
                ++count;
        }
    }
    return count;
}

// FUNCTION: 0x00753250
void CCItem::SetDamaged(int value)
{
    if (wearerId == 0xffffffff)
    {
        damaged.Set(value);
        if (location != 0)
        {
            location->ReAddItem(this);
        }
        vf64();
    }
}

// FUNCTION: 0x007532A0
int CCItem::GetPiercingType()
{
    int result = 0;
    if (g_rules != 0)
    {
        g_rules->GetInt(6, baseItemRow, 0x97f088c1, &result);
    }
    return result;
}

// FUNCTION: 0x007532D0
unsigned int CCItem::GetRuneSlotMask()
{
    return runeSlotMask.Get();
}

// From src/Game/0x007532E0_ItemTemplate_ReadDisplay.cpp
// FUNCTION: 0x007532E0
void __cdecl ItemTemplate::ReadDisplay(const CResRef &resourceName, ECString *name, ECString *icon,
                                       ECString *description, int *abilityId)
{
    ECString *p3 = icon;
    ECString *p4 = description;
    ECString *p2 = name;
    int *p5 = abilityId;
    CResGFF *self = new CExoGFF((void *)&resourceName, 0x7e9);
    if (self->loaded == 0 ? 0 : self->loaded)
    {
        unsigned int root;
        self->GetRootStruct(&root);
        int success = 0;
        // the empty char array gives the frame its /GS cookie
        struct IconString : ECString
        {
            char gsBuffer[0];
        } iconText;
        iconText.ECString::operator=(self->ReadFieldCExoString(&root, "Icon", &success, iconText));
        if (success == 0 || iconText.size() == 0)
        {
            unsigned int v = self->ReadFieldINT(&root, "BaseItem", &success, 0);
            g_rules->GetString(6, v, 0xa980657e, &iconText);
        }
        else
        {
            unsigned int idx = iconText.rfind(L'.');
            iconText.ECString::operator=(iconText.Left(idx));
        }
        p3->operator=(iconText);

        LocString ls;
        AssignTemplateLocString(ls, self->ReadFieldCExoLocString(&root, "LocalizedName", &success, ls));
        if (success != 0)
        {
            p2->operator=(*ls.GetText());
        }

        LocString ld;
        AssignTemplateLocString(ld, self->ReadFieldCExoLocString(&root, "Description", &success, ld));
        if (success != 0)
        {
            p4->operator=(*ld.GetText());
        }

        int id = self->ReadFieldINT(&root, "AbilityID", &success, 0);
        if (success != 0)
        {
            *p5 = id;
        }
    }
    delete self;
}

// FUNCTION: 0x00753670
void CCItem::SetPropertyEffectId(unsigned index, int effectId)
{
    propertyEffectIds[index] = effectId;
}

// FUNCTION: 0x007536C0
void CCItem::SetPropertyVfxId(unsigned index, int vfxId)
{
    propertyVfxIds[index] = vfxId;
}

// FUNCTION: 0x00753710
int CCItem::ReadEntryFields(CResGFF *gff, unsigned int *structHandle)
{
    int success = 0;
    int stackSizeValue = stackSize.Get();
    SetStackSize(gff->ReadFieldINT(structHandle, "StackSize", &success, stackSizeValue));
    unsigned char dropDef = droppable;
    unsigned char dropRead = gff->ReadFieldBYTE(structHandle, "Droppable", &success, dropDef);
    droppable = dropRead != 0;
    unsigned char stealRead = gff->ReadFieldBYTE(structHandle, "Stealable", &success, stealable);
    stealable = stealRead != 0;
    unsigned char infiniteDefault = infiniteStock.Get();
    unsigned char infinite = gff->ReadFieldBYTE(structHandle, "Infinite", &success, infiniteDefault);
    bool infiniteFlag = infinite != 0;
    infiniteStock.Set(infiniteFlag);
    vf64();
    return 1;
}

// FUNCTION: 0x00753800
int CCItem::LoadFromListEntry(CResGFF *gff, unsigned int *entry)
{
    int success = 0;
    ResRef res1 = gff->ReadFieldCResRef(entry, "TemplateResRef", &success, CResRef(""));
    if (success == 0)
    {
        ((CResRef *)&res1)
            ->CopyLowered(*(const CResRef *)&gff->ReadFieldCResRef(entry, "InventoryRes", &success, CResRef("")));
        if (success == 0)
            goto fields;
    }
    if (((CResRef *)&res1)->GetLength() > 0)
    {
        int ok = LoadTemplate(&res1, false, 0);
        success = ok;
        if (!ok)
            return false;
        wsA = res1.ToCString();
    }
fields:
    ReadEntryFields(gff, entry);
    int b = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, b);
    vf64();
    return true;
}

// FUNCTION: 0x007539B0
int CCItem::LoadModel(void *modelName, int unused)
{
    CreateAnimBase(1);
    AnimBase *anim = GetAnimation();
    Graphics::IBaseObject *cur = anim->modelLods->currentModel;
    if (cur != 0)
    {
        if (((ECBase::ECString *)cur->GetModelName())->operator==(*(const ECBase::ECString *)modelName))
        {
            return 1;
        }
        anim->Unload();
    }
    unsigned int g1 = CGameObject_data.Get();
    unsigned int g2 = CGameObject_data.Get();
    bool ok = anim->LoadModel(modelName, g2, g1, 1, &position, &placementRotation, 0);
    if (ok == true)
    {
        return 1;
    }
    ECBase::ECString tmp;
    unsigned short bi = baseItemRow;
    bool r = g_rules->GetString(6, bi, 0xe7779c8c, &tmp);
    if (r == true && tmp.size() > 0u)
    {
        unsigned int b = CGameObject_data.Get();
        anim->LoadModel(&tmp, CGameObject_data.Get(), b, 1, &position, &placementRotation, 0);
    }
    return 0;
}

// FUNCTION: 0x00753B10
void CCItem::EventHandler(int type, int a, void *data, int b, int c)
{
    if (type == 0x10)
    {
        g_clientExoApp->GetCreatureById(ownerId);
        if (1 < stackSize.Get())
        {
            SetStackSize(stackSize.Get() - 1);
        }
        else
        {
            ForScript_DestroyObject(0);
        }
    }
    else if (type == 0xb)
    {
        if (destroyable != 0)
        {
            ItemPossessor *loc = g_clientExoApp->GetItemPossessorById(ownerId);
            if (loc != 0)
            {
                loc->RemoveItemFromItsLocation(this, -1);
            }
        }
    }
    CCObject::EventHandler(type, a, data, b, c);
}

// FUNCTION: 0x00753BE0
void CCItem::ClearPropertyEffectIds()
{
    for (unsigned i = 0; i < propertyEffectIds.size(); ++i)
    {
        propertyEffectIds[i] = -1;
        propertyVfxIds[i] = -1;
    }
}

// FUNCTION: 0x00753C60
bool CCItem::IsStackable()
{
    return !defaultAmmo.Get() && GetMaxStackSize() > 1;
}

// FUNCTION: 0x00753C90
int CCItem::GetMaterialTypeMaterial()
{
    SmartData::Attribute<int> *a = &materialType;
    int local_4 = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(0x59);
    if (table != 0)
    {
        table->GetIntByRowId(a->Get(), 0x56bce3d9, &local_4);
    }
    return local_4;
}

// FUNCTION: 0x00753CE0
float CCItem::GetStat(int statId)
{
    unsigned int columnHash = GetStatColumnHash(statId);
    float value = 0.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6e);
    if (table != 0)
    {
        table->GetFloatByRowId(baseItemRow, columnHash, &value);
    }
    float mult = 1.0f;
    int rowId = GetMaterialTypeMaterial();
    if (rowId != 0)
    {
        table = g_rules->gdaStore->FindTable(0x9f);
        if (table != 0)
        {
            table->GetFloatByRowId(rowId, columnHash, &mult);
        }
    }
    if (mult <= 0.0f)
    {
        mult = 1.0f;
    }
    return mult * value;
}

// FUNCTION: 0x00753D90
unsigned int CCItem::GetRuneSlotCount()
{
    int slots = 0;
    if (HasRunes(&scriptVariables))
    {
        int baseSlots = 0;
        int materialSlots = 0;
        GdaStore *store = g_rules->gdaStore;
        C2DASource *baseTable = store->FindTable(6);
        C2DASource *materialTable = g_rules->gdaStore->FindTable(0x9f);
        if (baseTable != 0 && materialTable != 0)
        {
            if (baseTable->GetIntByRowId(GetBaseItem(), 0x17132ec, &baseSlots))
                slots = baseSlots;
            if (materialTable->GetIntByRowId(GetMaterialTypeMaterial(), 0x17132ec, &materialSlots))
                slots += materialSlots;
        }
    }
    int bounded = ((slots <= 0) - 1) & slots;
    return bounded < 5 ? bounded : 5;
}

// FUNCTION: 0x00753E70
void *CCItem::GetModelObject()
{
    if (wearerId == 0xffffffff)
    {
        return 0;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(wearerId);
    Equipment *eq0 = creature->equipment.Get();
    CCItem *i0 = eq0->slots.ItemIn(0);
    Equipment *eq1 = creature->equipment.Get();
    CCItem *i1 = eq1->slots.ItemIn(1);
    Equipment *eq2 = creature->equipment.Get();
    CCItem *i2 = eq2->slots.ItemIn(2);
    int slot = -1;
    if (i0 != 0 && ItemMatchesWearer(i0, this))
    {
        slot = 3;
    }
    else if (i1 != 0 && ItemMatchesWearer(i1, this))
    {
        slot = 4;
    }
    else if (i2 != 0 && ItemMatchesWearer(i2, this))
    {
        slot = 4;
    }
    AnimBaseWield *anim = (AnimBaseWield *)creature->GetAnimation();
    if (anim == 0)
    {
        return 0;
    }
    if (slot != -1 && (anim->flags & 2) != 0)
    {
        return (void *)anim->GetWeapon(slot);
    }
    return creature->CCObject::GetCurrentModel();
}

// FUNCTION: 0x00753FA0
void CCItem::RegisterHandler_RepairItemMessage()
{
    RepairItemHandler *h = new RepairItemHandler();
    if ((RepairItemMessage::GetType::s_guard & 1) == 0)
    {
        RepairItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RepairItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &RepairItemMessage::s_classInfo, h);
}

// FUNCTION: 0x00754020
void CCItem::SaveToStruct(void *saveBlock)
{
    Gff4::BlockRef *block = static_cast<Gff4::BlockRef *>(saveBlock);
    if (!block->block)
        return;
    CCObject::SaveToStruct(block);
    unsigned char byte = droppable != 0;
    block->SetUInt8(Gff4::FieldId::SavegameItemDroppable, &byte);
    if (block->HasField(Gff4::FieldId::SavegameItemStealable))
    {
        byte = stealable != 0;
        block->SetUInt8(Gff4::FieldId::SavegameItemStealable, &byte);
    }
    {
        int early = stackSize.Get();
        block->SetInt32(Gff4::FieldId::ItemStackSize, &early);
    }
    {
        unsigned int early = abilityId.Get();
        block->SetUInt32(Gff4::FieldId::ItemAbilityID, &early);
    }
    {
        if (block->HasField(Gff4::FieldId::ItemCraftingRecipeID))
        {
            int early = recipeId.Get();
            block->SetInt32(Gff4::FieldId::ItemCraftingRecipeID, &early);
        }
        if (block->HasField(Gff4::FieldId::SavegameItemDamaged))
        {
            byte = (unsigned char)damaged.Get();
            block->SetUInt8(Gff4::FieldId::SavegameItemDamaged, &byte);
        }
    }
    Gff4::Field *field = static_cast<Gff4::Field *>(block->GetField(Gff4::FieldId::ItemSubitemsResRefs));
    if (field && (field->typeWord & 0xffff) == 14)
    {
        Gff4::BlockRef list;
        block->GetStructFieldRef(&list, Gff4::FieldId::ItemSubitemsResRefs);
        if (list.block)
        {
            ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
            unsigned int count = runes->InlineSize();
            unsigned int i;
            bool hasRune = false;
            for (i = 0; i < count; i++)
            {
                if ((*runes)[i] != ~0u)
                {
                    hasRune = true;
                    break;
                }
            }
            if (!hasRune)
            {
                list.ResizeList(0);
            }
            else
            {
                list.ResizeList(count);
                i = 0;
                do
                {
                    {
                        ECBase::ECString str;
                        CCItem *item = g_clientExoApp->GetItemById((*runes)[i]);
                        if (item)
                            str = item->wsA;
                        list.SetListElementString(i, &str);
                    }
                    ++i;
                } while (i < count);
            }
        }
    }
    int value;
    Gff4::BlockRef powerList, effectList, propertyList, vfxList;
    block->GetStructFieldRef(&propertyList, Gff4::FieldId::ItemProperties);
    block->GetStructFieldRef(&powerList, Gff4::FieldId::ItemPropertyPowers);
    block->GetStructFieldRef(&effectList, Gff4::FieldId::ItemPropertyEffectID);
    block->GetStructFieldRef(&vfxList, Gff4::FieldId::ItemPropertyVFXID);
    if (propertyList.block && powerList.block && effectList.block && vfxList.block)
    {
        ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
        unsigned int count = props->InlineSize();
        propertyList.ResizeList(count);
        powerList.ResizeList(count);
        effectList.ResizeList(count);
        vfxList.ResizeList(count);
        unsigned int i = 0;
        if (i < count)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > *powers = propertyPowers.GetValueAddress();
            do
            {
                value = (*props)[i].Get();
                propertyList.SetListElementDword(i, &value);
                value = (*powers)[i].Get();
                powerList.SetListElementDword(i, &value);
                effectList.SetListElementDword(i, (int *)&propertyEffectIds[i]);
                vfxList.SetListElementDword(i, (int *)&propertyVfxIds[i]);
                ++i;
            } while (i < count);
        }
    }
    if (block->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyID))
        block->SetInt32(Gff4::FieldId::SavegameItemCurrentVFXPropertyID, &currentVfxPropertyId);
    if (block->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower))
        block->SetUInt32(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, &currentVfxPower);
    if (block->HasField(Gff4::FieldId::ItemBaseCost))
    {
        value = baseCost;
        block->SetInt32(Gff4::FieldId::ItemBaseCost, &value);
    }
    value = cost.Get();
    block->SetInt32(Gff4::FieldId::ItemCost, &value);
    if (block->HasField(Gff4::FieldId::SavegameItemIrremovable))
    {
        byte = irremovable.Get();
        block->SetUInt8(Gff4::FieldId::SavegameItemIrremovable, &byte);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemIndestructible))
    {
        byte = indestructible.Get();
        block->SetUInt8(Gff4::FieldId::SavegameItemIndestructible, &byte);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemMaterialType))
    {
        value = materialType.Get();
        block->SetInt32(Gff4::FieldId::SavegameItemMaterialType, &value);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemInfinite))
    {
        byte = infiniteStock.Get() != 0;
        block->SetUInt8(Gff4::FieldId::SavegameItemInfinite, &byte);
    }
    if (block->HasField(Gff4::FieldId::SavegameItemHeraldry))
    {
        byte = heraldry;
        block->SetUInt8(Gff4::FieldId::SavegameItemHeraldry, &byte);
    }
}

// FUNCTION: 0x007545F0
unsigned char CCItem::LoadPlacementFromStruct(void *gff4Struct, int b)
{
    if (!CCObject::LoadPlacementFromStruct(gff4Struct, b))
    {
        return 0;
    }
    Gff4::StructReader *reader = (Gff4::StructReader *)gff4Struct;
    b = baseItemRow;
    Gff4::TemplateView viewBuf;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&viewBuf))->FindFieldById(1000);
    int v = reader->ReadDword((unsigned int *)field, (unsigned int *)&b);
    ((CItem *)this)->SetBaseItem(v);
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        unsigned short row = baseItemRow;
        if (table->FindRow(row) != -1)
        {
            b = stackSize.Get();
            SetStackSize(static_cast<int>(reader->ReadDwordById(Gff4::FieldId::ItemStackSize, (unsigned int *)&b)));
            *(unsigned char *)&b = variation;
            ((CItem *)this)->SetVariation(reader->ReadByteById(Gff4::FieldId::ItemModelVariation, (unsigned char *)&b));
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x007546F0
void CCItem::RegisterDataTree()
{
    if (!dataTreeRegistered)
    {
        dataTreeRegistered = true;
        struct
        {
            int x, y;
        } size;
        GetInventorySize(&size.x);
        SmartData::Attribute<int> *base = &baseItemId;
        base->Set(GetBaseItem());
        sizeX.Set(size.x);
        sizeY.Set(size.y);
        icon.Set(iconName);
        equippableSlots.Set(GetEquippableSlots());
        int mask = 0;
        g_rules->GetInt(6, base->Get(), 0x7af8b426, &mask);
        runeSlotMask.Set(mask);
        baseItemType = 0;
        g_rules->GetInt(6, base->Get(), 0x12a02374, &baseItemType);
        showMaterial = 0;
        g_rules->GetInt(6, base->Get(), 0x66f63962, &showMaterial);
        AddNamedMember(L"BaseItemID", &baseItemId);
        AddNamedMember(L"MaterialType", &materialType);
        AddNamedMember(L"MaterialProgression", &materialProgression);
        AddNamedMember(L"Description", &description);
        AddNamedMember(L"SizeX", &sizeX);
        AddNamedMember(L"SizeY", &sizeY);
        AddNamedMember(L"Icon", &icon);
        AddNamedMember(L"EquippableSlots", &equippableSlots);
        AddNamedMember(L"StackSize", &stackSize);
        AddNamedMember(L"StackingGroupID", &stackingGroupId);
        AddNamedMember(L"AbilityID", &abilityId);
        AddNamedMember(L"Cost", &cost);
        AddNamedMember(L"StoreFlag", &storeFlag);
        AddNamedMember(L"DefaultAmmo", &defaultAmmo);
        AddNamedMember(L"Damaged", &damaged);
        AddNamedMember(L"Unique", &unique);
        AddNamedMember(L"Properties", &properties);
        AddNamedMember(L"PropertyPowers", &propertyPowers);
        AddNamedMember(L"RuneSlots", &runeSlots);
        AddNamedMember(L"RuneSlotMask", &runeSlotMask);
        AddNamedMember(L"NewlyAcquired", &newlyAcquired);
        AddNamedMember(L"Irremovable", &irremovable);
        AddNamedMember(L"Indestructible", &indestructible);
        AddNamedMember(L"InfiniteStock", &infiniteStock);
        AddNamedMember(L"RecipeID", &recipeId);
    }
    vf64();
}

// FUNCTION: 0x00755270
void CCItem::GetRequirement(int index, int *property, float *value, CCCreature *creature)
{
    *property = 0;
    *value = 0.0f;
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (table != 0)
    {
        unsigned int h1, h2;
        switch (index)
        {
        case 0:
            h1 = 0x4f10f824;
            h2 = 0xe9cd3a6c;
            break;
        case 1:
            h1 = 0x643dabe7;
            h2 = 0x67423d8f;
            break;
        default:
            return;
        }
        table->GetIntByRowId(baseItemRow, h1, property);
        table->GetFloatByRowId(baseItemRow, h2, value);
        int material = GetMaterialTypeMaterial();
        if (material != 0)
        {
            C2DASource *t2 = g_rules->gdaStore->FindTable(0x9f);
            if (t2 != 0)
            {
                float tmp = 0.0f;
                t2->GetFloatByRowId(material, 0xa8da350f, &tmp);
                *value = *value + tmp;
            }
        }
        if (creature != 0 && *property == 1)
        {
            SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr = &creature->stats;
            CCCreatureStats *stats = attr->Get();
            if (stats->HasAbility(0x427f, 2))
            {
                float b;
                float a = GetCreaturePropertyValue(attr->Get()->properties, 1);
                b = GetCreaturePropertyValue(attr->Get()->properties, 4);
                if (b > a)
                    *property = 4;
            }
        }
    }
}

// FUNCTION: 0x00755430
void CCItem::RecalculateCost()
{
    float scale = 1.0f;
    int row = 1;
    C2DASource *t = g_rules->gdaStore->FindTable(0x59);
    if (t)
        t->GetIntByRowId(materialType.Get(), 0x56bce3d9, &row);
    t = g_rules->gdaStore->FindTable(0x9f);
    if (t)
        t->GetFloatByRowId(row, 0x74e8ea95, &scale);
    SmartData::Attribute<int> *costAttr = &this->cost;
    costAttr->Set((int)(baseCost * scale));
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
    unsigned int n = props->InlineSize();
    ECBase::ECDynArray<SmartData::Attribute<int> > *powers = propertyPowers.GetValueAddress();
    unsigned int m = powers->InlineSize();
    if (n == m)
    {
        unsigned int i = 0;
        if (i < n)
        {
            do
            {
                int mult = 0;
                t = g_rules->gdaStore->FindTable(0x6b);
                if (t)
                    t->GetIntByRowId((*props)[i].Get(), 0xb28db889, &mult);
                int amount = (*powers)[i].Get();
                amount *= mult;
                *costAttr += amount;
            } while (++i < n);
        }
        if (GetBaseItemType() == 7 && costAttr->Get() > 0)
        {
            int v = (int)(costAttr->Get() * 0.33);
            if (v > 1)
                v = (int)(costAttr->Get() * 0.33);
            else
                v = 1;
            costAttr->Set(v);
        }
    }
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    unsigned int rn = runes->InlineSize();
    for (unsigned int i = 0; i < rn; ++i)
    {
        unsigned int id = (*runes)[i];
        if (id != 0xffffffff)
        {
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (item)
                *costAttr += item->cost.Get();
        }
    }
}

// FUNCTION: 0x007556D0
void CCItem::SumPropertyPower(int propertyId, int *sum, char includeRunes)
{
    unsigned int i = 0;
    for (; i < properties.GetValueAddress()->InlineSize(); ++i)
    {
        if ((*properties.GetValueAddress())[i].Get() == propertyId)
            *sum += (*propertyPowers.GetValueAddress())[i].Get();
    }
    if (includeRunes == 1)
    {
        for (i = 0; i < runeSlots.GetValueAddress()->InlineSize(); ++i)
        {
            CCItem *item = g_clientExoApp->GetItemById((*runeSlots.GetValueAddress())[i]);
            if (item)
                item->SumPropertyPower(propertyId, sum, 1);
        }
    }
}

// FUNCTION: 0x00755820
int CCItem::LoadTemplate(void *resref, bool flag, void *tagInfo)
{
    ECBase::ECString *tag = static_cast<ECBase::ECString *>(tagInfo);
    if (tag != 0 && tag->size() != 0)
        SetTag(tag);
    ECBase::ECString name;
    static_cast<ResRef *>(resref)->ToString(&name);
    if (!(char)ECFileAccess::Aliases::Get()->HasExtensionOfThree(&name))
    {
        name.append(L".");
        int type = 0x7e9;
        name.append(ECFileAccess::Aliases::Get()->GetExtensionForType(&type));
    }
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    Gff4::ImageView view(res.Data(), res.Size());
    if (view.IsValid())
    {
        Gff4::StructReader reader;
        if (!LoadPlacementFromStruct(view.GetRootStructReader(&reader), flag ? 9 : 1))
            return 0;
    }
    else
    {
        CExoGFF *gff = new CExoGFF(resref, 0x7e9);
        if (!gff->loaded)
        {
            delete gff;
            return 0;
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        if (!ReadFields(gff, &root, flag ? 9 : 1))
        {
            delete gff;
            return 0;
        }
        delete gff;
    }
    return 1;
}

// FUNCTION: 0x00755A70
bool CCItem::CanMergeWith(CCItem *other)
{
    if (!(tagText == other->tagText))
        goto fail;
    int t = other->materialType.Get();
    if (materialType.Get() != t)
        goto fail;
    t = other->abilityId.Get();
    if ((int)abilityId.Get() != t)
        goto fail;
    t = other->storeFlag.Get();
    if ((int)storeFlag.Get() != t)
        goto fail;
    t = other->damaged.Get();
    if (damaged.Get() != t)
        goto fail;
    bool b = other->indestructible.Get();
    if (indestructible.Get() != b)
        goto fail;
    b = other->irremovable.Get();
    if (irremovable.Get() != b)
        goto fail;

    bool result = false;
    int count = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> > *a = properties.GetValueAddress();
    if (a->RawFirst() == 0)
        count = 0;
    else
        count = (int)(a->RawLast() - a->RawFirst());
    ECBase::ECDynArray<SmartData::Attribute<int> > *o = other->properties.GetValueAddress();
    int ocount = 0;
    if (o->RawFirst() == 0)
        ocount = 0;
    else
        ocount = (int)(o->RawLast() - o->RawFirst());
    if (count != ocount)
        return (volatile bool &)result;

    result = true;
    ECBase::ECDynArray<SmartData::Attribute<int> > *thisVec = properties.GetValueAddressForChange();
    ECBase::ECDynArray<SmartData::Attribute<int> > *otherProps = other->properties.GetValueAddressForChange();
    ECBase::ECDynArray<SmartData::Attribute<int> > *thisPP = propertyPowers.GetValueAddress();
    ECBase::ECDynArray<SmartData::Attribute<int> > *otherPP = other->propertyPowers.GetValueAddress();
    unsigned int idx = 0;
    if (idx >= thisVec->size())
        return (volatile bool &)result;
    while (true)
    {
        int i = otherProps->IndexOf((*thisVec)[idx]);
        if (i == -1 || !((*thisPP)[idx] == (*otherPP)[i]))
        {
            result = false;
            break;
        }
        ++idx;
        if (idx >= thisVec->size())
            break;
    }
    return (volatile bool &)result;
fail:
    return false;
}

// FUNCTION: 0x00755CB0
int CCItem::CanStack(void *other)
{
    CCItem *o = (CCItem *)other;
    if (o->IsStackable())
    {
        if (IsStackable())
        {
            int a = o->stackSize.Get();
            int b = o->GetMaxStackSize();
            if (a < b)
            {
                if (CanMergeWith(o))
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00755D10
bool CCItem::MergeStack(CCItem *other)
{
    if ((unsigned char)other->CanStack(this) != 0)
    {
        if (infiniteStock.Get())
        {
            return true;
        }
        C2DASource *table = g_rules->gdaStore->FindTable(6);
        if (table != 0)
        {
            if (table->FindRow(GetBaseItem()) == -1)
                return false;
            {
                struct
                {
                    int maxStack;
                    int first;
                } values;
                values.maxStack = 0;
                if (table->GetIntByRowId(GetBaseItem(), 0x39974122, &values.maxStack) == true)
                {
                    SmartData::Attribute<int> *otherStack = &other->stackSize;
                    values.first = stackSize.Get();
                    int second = otherStack->Get();
                    int first = (volatile int &)values.first;
                    int limit = (volatile int &)values.maxStack;
                    if (first + second > limit)
                    {
                        int thisSize = stackSize.Get();
                        SetStackSize(limit);
                        CCItem *remaining = (CCItem *volatile &)other;
                        remaining->SetStackSize(otherStack->Get() + (thisSize - values.maxStack));
                        return false;
                    }
                    SetStackSize(stackSize.Get() + otherStack->Get());
                    vf64();
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00755E50
bool CCItem::IgnoresRequirements()
{
    int raw[sizeof(SmartData::Attribute<int>) / 4];
    int v = (int)CRules::GetGlobalFloat(0x12, 0x3fc13de1, 0.0f);
    new (&raw) SmartData::Attribute<int>(v);
    SmartData::Attribute<int> *attr = (SmartData::Attribute<int> *)&raw;
    bool r = properties.GetValueAddress()->Contains(*attr);
    attr->SmartData::Attribute<int>::~Attribute();
    return r;
}

// FUNCTION: 0x00755EB0
template <>
inline __declspec(noinline) void ECBase::ECDynArray<SmartData::Attribute<int> >::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x00755F60
CCItem::~CCItem()
{
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        int id = CGameObject_data.Get();
        module->RemoveNamedSlot(&tagText, id);
    }
    ECBase::ECDynArray<unsigned int> *arr = runeSlots.GetValueAddress();
    unsigned int n = arr->InlineSize();
    for (unsigned int i = 0; i < n; ++i)
    {
        unsigned int id = (*arr)[i];
        if (id != 0xffffffff)
        {
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (item != 0)
            {
                delete item;
            }
        }
    }
    if (GetArea() != 0)
    {
        RemoveFromArea();
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    ReleaseAnimation();
}

// FUNCTION: 0x00756270
Messages::ClassInfo *CCItem::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007562E0
void CCItem::RemoveProperty(int propertyId)
{
    // the key lives in raw storage and is destroyed by hand: the original
    // registers no unwind state for it (no EH frame; see IgnoresRequirements)
    int raw[sizeof(SmartData::Attribute<int>) / 4];
    SmartData::Attribute<int> *key = reinterpret_cast<SmartData::Attribute<int> *>(raw);
    new (raw) SmartData::Attribute<int>(propertyId);
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = properties.GetValueAddress();
    bool found = props->Contains(*key);
    key->SmartData::Attribute<int>::~Attribute();
    if (found)
    {
        new (raw) SmartData::Attribute<int>(propertyId);
        unsigned int index = props->IndexOf(*key);
        key->SmartData::Attribute<int>::~Attribute();
        properties.GetValueAddressForChange()->RemoveAt(index);
        properties.NotifyObservers();
        propertyPowers.GetValueAddressForChange()->RemoveAt(index);
        propertyPowers.NotifyObservers();
        propertyEffectIds.RemoveAt(index);
        propertyVfxIds.RemoveAt(index);
        if (location)
        {
            _ReadWriteBarrier();
            location->ReAddItem(this);
        }
        vf64();
    }
}

// FUNCTION: 0x00756510
void PropertyArrayReserve::ReserveIfLarger(unsigned int count)
{
    if (count > InlineSize())
    {
        reserve(count);
    }
}

// FUNCTION: 0x00756540
void CCItem::SetMaterialType(int type)
{
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    unsigned int oldCount = runes->InlineSize();
    CCCreature *wearer;
    GetWearer(wearerId, wearer);
    if (wearer)
        wearer->stats.Get()->ApplyItemStats(this, -1.0f);
    materialType.Set(type);
    if (wearer)
    {
        wearer->stats.Get()->ApplyItemStats(this, 1.0f);
        CAppearance *appearance = wearer->appearance;
        if (appearance)
        {
            Equipment *equipment = wearer->equipment.Get();
            unsigned char slot = CAppearance::SlotOfInventorySlot(equipment->slots.GetSlotOfItem(this));
            if (slot < 7)
            {
                appearance->SetSlotMaterialType(slot, materialType.Get());
                wearer->SetAppearance(appearance, false, false, false);
                wearer->RecheckWeaponsDrawn(true, true);
            }
        }
    }
    unsigned int newCount = GetRuneSlotCount();
    if (oldCount != newCount)
    {
        if (oldCount > newCount)
        {
            for (unsigned int i = newCount; i < oldCount; ++i)
            {
                unsigned int id = (*runes)[i];
                if (id != ~0u)
                {
                    CCItem *rune = g_clientExoApp->GetItemById(id);
                    if (rune)
                        delete rune;
                }
            }
        }
        GetRuneArrayOpaque(runeSlots)->Resize(newCount, ~0u);
        runeSlots.NotifyObservers();
    }
    if (location)
        location->ReAddItem(this);
    RecalculateCost();
    vf64();
}

// FUNCTION: 0x00756800
bool CCItem::AddProperty(int propertyId, int power, int effectId, int vfxId)
{
    bool added = false;
    bool canAdd;
    {
        int raw[sizeof(SmartData::Attribute<int>) / 4];
        SmartData::Attribute<int> *a = (SmartData::Attribute<int> *)raw;
        new (a) SmartData::Attribute<int>(propertyId);
        canAdd = !properties.GetValueAddress()->Contains(*a);
        a->SmartData::Attribute<int>::~Attribute();
    }
    if (canAdd)
    {
        {
            SmartData::Attribute<int> a2(propertyId);
            ECBase::ECDynArray<SmartData::Attribute<int> > *v = properties.GetValueAddressForChange();
            v->push_back(a2);
        }
        properties.NotifyObservers();
        {
            SmartData::Attribute<int> c(power);
            ECBase::ECDynArray<SmartData::Attribute<int> > *v = propertyPowers.GetValueAddressForChange();
            v->push_back(c);
        }
        propertyPowers.NotifyObservers();
        propertyEffectIds.push_back(effectId);
        propertyVfxIds.push_back(vfxId);
        if (location)
        {
            _ReadWriteBarrier();
            location->ReAddItem(this);
        }
        added = true;
    }
    vf64();
    return added;
}

// FUNCTION: 0x00756950
void CCItem::CollectProperties(ECBase::ECDynArray<int> *out, char includeRunes)
{
    unsigned int i = 0;
    for (; i < properties.GetValueAddress()->InlineSize(); ++i)
    {
        int id = (*properties.GetValueAddress())[i].Get();
        if (out->IndexOf(id) == -1)
            out->push_back(id);
    }
    if (includeRunes == 1)
    {
        for (i = 0; i < runeSlots.GetValueAddress()->InlineSize(); ++i)
        {
            CCItem *item = g_clientExoApp->GetItemById((*runeSlots.GetValueAddress())[i]);
            if (item != 0)
                item->CollectProperties(out, 1);
        }
    }
}

// FUNCTION: 0x00756A40
CCItem::CCItem(int id, int baseItem)
    : CCObject(DAT_00B593FD, id), CItem(), runeSlots(ECBase::ECDynArray<unsigned int>(0)),
      runeSlotMask((unsigned int &)(id = 0)), location(0), baseItemId((int &)(id = 0)), materialType((int &)(id = 0)),
      materialProgression((int &)(id = 0)), description(LocString()), sizeX((int &)(id = 0)), sizeY((int &)(id = 0)),
      icon(ECBase::ECString()), equippableSlots((unsigned int &)(id = 0)), cost((int &)(id = 0)),
      storeFlag((unsigned int &)(id = 0)), defaultAmmo((*(bool *)&id = false)), damaged((int &)(id = 0)),
      stackSize((int &)(id = 1)), stackingGroupId((unsigned int &)(id = 0)), unique((int &)(id = 0)),
      newlyAcquired((*(bool *)&id = false)), irremovable((*(bool *)&id = false)),
      indestructible((*(bool *)&id = false)), infiniteStock((*(bool *)&id = false)),
      abilityId((unsigned int &)(id = 200000)), recipeId((int &)(id = 0)),
      properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), propertyEffectIds(0), propertyVfxIds(0),
      dataTreeRegistered(false), reservations(0)
{
    InitDefaults(baseItem);
}

// FUNCTION: 0x00756DA0
CCItem::CCItem(const CCItem &other)
    : CCObject(DAT_00B593FD, -1), CItem(other), runeSlots(ECBase::ECDynArray<unsigned int>(0)), runeSlotMask(0u),
      location(0), baseItemId(0), materialType(0), materialProgression(0), description(LocString()), sizeX(0), sizeY(0),
      icon(ECBase::ECString()), equippableSlots(0u), cost(0), storeFlag(0u), defaultAmmo(false), damaged(0),
      stackSize(other.stackSize), stackingGroupId(other.stackingGroupId), unique(0), newlyAcquired(false),
      irremovable(false), indestructible(false), infiniteStock(false), abilityId(0u), recipeId(0),
      properties(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      propertyPowers(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), propertyEffectIds(0), propertyVfxIds(0),
      dataTreeRegistered(false), reservations(0)
{
}

// FUNCTION: 0x007570F0
void __cdecl CCItem::SaveSchema(Gff4::Template *schema, void *arg2)
{
    CCObject::SaveSchema_IdTagPosition(schema, (int)arg2);
    CCObject::SaveSchema_TemplateResRef(schema, (int)arg2);
    CCObject::SaveSchema_Plot(schema, (int)arg2);
    CCObject::SaveSchema_ScriptVarTable(schema, (int)arg2);
    CCObject::SaveSchema_EffectList(schema, arg2);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemDroppable, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemStealable, 0);
    AddSchemaField(schema, Gff4::FieldId::ItemStackSize, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemAbilityID, 4);
    AddSchemaField(schema, Gff4::FieldId::ItemCraftingRecipeID, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemProperties, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyPowers, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyEffectID, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::ItemPropertyVFXID, 0x80000005);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemCurrentVFXPropertyID, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, 4);
    AddSchemaField(schema, Gff4::FieldId::ItemSubitemsResRefs, 0x8000000e);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemDamaged, 0);
    AddSchemaField(schema, Gff4::FieldId::ItemBaseCost, 5);
    AddSchemaField(schema, Gff4::FieldId::ItemCost, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemIrremovable, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemIndestructible, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemMaterialType, 5);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemInfinite, 0);
    AddSchemaField(schema, Gff4::FieldId::SavegameItemHeraldry, 0);
}

// FUNCTION: 0x007572D0
int CCItem::ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int flags)
{
    int success;
    ECBase::ECString initialName(L"<CCItem>");
    nameAttribute.GetValueAddress()->SetText(initialName);
    nameAttribute.NotifyObservers();
    CCObject::ReadFields(gff, gffStruct, flags);
    SetBaseItem(gff->ReadFieldINT(gffStruct, "BaseItem", &success, GetBaseItem()));
    ForScript_SetLocName(
        gff->ReadFieldCExoLocString(gffStruct, "LocalizedName", &success, *nameAttribute.GetValueAddress()));
    SetDescription(gff->ReadFieldCExoLocString(gffStruct, "Description", &success, *description.GetValueAddress()));
    SetInvSubgroup(gff->ReadFieldINT(gffStruct, "InvSubgroup", &success, GetInvSubgroup()));
    C2DASource *table = g_rules->gdaStore->FindTable(6);
    if (!table || table->FindRow(GetBaseItem()) == -1)
    {
        return 0;
    }
    else
    {
        unsigned int entry;
        ECBase::ECString tag;
        ECBase::ECString::Format(&tag, L"(%u)%ls", CGameObject_data.Get(), tagText.c_str());
        vf70(tag.c_str());
        int defaultStackSize = stackSize.Get();
        SetStackSize(gff->ReadFieldINT(gffStruct, "StackSize", &success, defaultStackSize));
        SetVariation(gff->ReadFieldBYTE(gffStruct, "ModelVariation", &success, GetVariation()));
        SetMaterialType(gff->ReadFieldINT(gffStruct, "Material", &success, materialType.Get()));
        int progression = gff->ReadFieldINT(gffStruct, "MaterialProgress", &success, materialProgression.Get());
        materialProgression.Set(progression);
        heraldry = gff->ReadFieldBYTE(gffStruct, "Heraldry", &success, GetHeraldry());
        tintOverride = gff->ReadFieldINT(gffStruct, "TintOverride", &success, GetTintOverride());
        int ability = gff->ReadFieldINT(gffStruct, "AbilityID", &success, abilityId.Get());
        if (ability < 0)
        {
            ability = 200000;
        }
        SetAbilityId(ability);
        int recipe = gff->ReadFieldINT(gffStruct, "CraftingRecipeID", &success, recipeId.Get());
        recipeId.Set(recipe);
        int onHit = gff->ReadFieldINT(gffStruct, "OnHitEffectID", &success, 200000);
        int onHitPower = gff->ReadFieldINT(gffStruct, "OnHitPower", &success, 0);
        unsigned int hasOnHit = onHit != 200000 && onHitPower > 0;
        char list[20];
        if (gff->GetList(list, gffStruct, "PropertiesList"))
        {
            PropertyArray *ids = properties.GetValueAddress();
            ids->Clear(false);
            properties.NotifyObservers();
            PropertyArray *powers = propertyPowers.GetValueAddress();
            powers->Clear(false);
            propertyPowers.NotifyObservers();
            propertyEffectIds.Clear(false);
            propertyVfxIds.Clear(false);
            unsigned int count = gff->GetListCount(list) + hasOnHit;
            static_cast<PropertyArrayReserve *>(ids)->ReserveIfLarger(count);
            static_cast<PropertyArrayReserve *>(powers)->ReserveIfLarger(count);
            propertyEffectIds.ReserveIfAboveSize(count);
            propertyVfxIds.ReserveIfAboveSize(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                if (gff->GetListElement(&entry, list, i))
                {
                    int id = gff->ReadFieldINT(&entry, "PropertyID", &success, -1);
                    int power = gff->ReadFieldINT(&entry, "PropertyPower", &success, -1);
                    if (id != -1 && power != -1)
                    {
                        AddProperty(id, power, -1, -1);
                    }
                }
            }
            if (hasOnHit > 0)
            {
                AddProperty(onHit, onHitPower, -1, -1);
            }
        }
        ECBase::ECString iconText = gff->ReadFieldCExoString(gffStruct, "Icon", &success, L"");
        if (iconText.size())
        {
            iconText = iconText.Left(iconText.rfind(L'.'));
            iconName = iconText;
        }
        SetDroppable(gff->ReadFieldBYTE(gffStruct, "Droppable", &success, 0) != 0);
        stealable = gff->ReadFieldBYTE(gffStruct, "Stealable", &success, 0) != 0;
        SetDamaged(gff->ReadFieldBYTE(gffStruct, "Damaged", &success, 0));
        baseCost = gff->ReadFieldINT(gffStruct, "Cost", &success, cost.Get());
        SetUnique(gff->ReadFieldBYTE(gffStruct, "Unique", &success, 0));
        bodyTintMaskOverride = gff->ReadFieldINT(gffStruct, "BodyTintMask", &success, bodyTintMaskOverride);
        bodyTintOverride = gff->ReadFieldINT(gffStruct, "BodyTint", &success, bodyTintOverride);
        RegisterDataTree();
        RecalculateCost();
        vf64();
        return 1;
    }
}

// FUNCTION: 0x007579F0
void CCItem::RemovePropertyVfx(CCItem *item)
{
    if (item->currentVfxPropertyId != 200000)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
        int dummy = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x4fe5e973, &dummy);
        void *found = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x9512145e, (int *)&found);
        if (found)
        {
            EffectMatcherVector matchers(0);
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::CreatorIs;
                m.arg = item->CGameObject_data.Get();
                m.flag = false;
                matchers.push_back(m);
            }
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::DurationTypeIs;
                m.arg = 4;
                m.flag = false;
                matchers.push_back(m);
            }
            {
                EffectMatcher m;
                m.fn = (void *)EffectMatcher::AbilityIs;
                m.arg = item->currentVfxPropertyId;
                m.flag = false;
                matchers.push_back(m);
            }
            item->immediate = 1;
            item->RemoveMatchingEffects(&matchers, true);
            item->immediate = 0;
            int index;
            {
                int tmpRaw[sizeof(SmartData::Attribute<int>) / 4];
                SmartData::Attribute<int> *tmp = (SmartData::Attribute<int> *)tmpRaw;
                new (tmp) SmartData::Attribute<int>(this->currentVfxPropertyId);
                index = this->properties.GetValueAddress()->IndexOf(*tmp);
                tmp->SmartData::Attribute<int>::~Attribute();
            }
            if (index >= 0)
            {
                this->SetPropertyVfxId(index, -1);
            }
            item->currentVfxPropertyId = 200000;
            item->currentVfxPower = 0;
        }
    }
}

// FUNCTION: 0x00757B90
void CCItem::RemoveCreatedEffects(CCObject *wearer, unsigned int creatorId)
{
    if (creatorId == 0xffffffff)
        creatorId = CGameObject_data.Get();
    EffectMatcher m;
    EffectMatcherVector matchers(0);
    m.fn = (void *)&EffectMatcher::CreatorIs;
    m.arg = creatorId;
    m.flag = false;
    matchers.push_back(m);
    m.fn = (void *)&EffectMatcher::DurationTypeIs;
    m.arg = 4;
    m.flag = false;
    matchers.push_back(m);
    wearer->RemoveMatchingEffects(&matchers, true);
    immediate = 1;
    RemoveMatchingEffects(&matchers, true);
    immediate = 0;
    RemovePropertyVfx(this);
    ClearPropertyEffectIds();
    unsigned int i = 0;
    ECBase::ECDynArray<unsigned int> *slots = runeSlots.GetValueAddress();
    for (; i < slots->InlineSize(); ++i)
    {
        unsigned int *runeId;
        if (i < runeSlots.GetValueAddress()->InlineSize())
        {
            runeId = &runeSlots.GetValueAddress()->RawFirst()[i];
        }
        else
        {
            runeId = &ECBase::ECDynArray<unsigned int>::s_default;
        }
        CCItem *item = g_clientExoApp->GetItemById(*runeId);
        if (item)
            item->RemoveCreatedEffects(wearer, creatorId);
    }
    this->vf64();
}

// FUNCTION: 0x00757CF0
void CCItem::RemovePropertyEffects(CCObject *creature, unsigned index)
{
    EffectMatcherVector matchers(0);
    PushBackMatcher(matchers, &EffectMatcher::IdIs, propertyEffectIds[index], false);
    creature->RemoveMatchingEffects(&matchers, true);
    propertyEffectIds[index] = -1;
    matchers.ECBase::ECDynArray<EffectMatcher>::Clear(false);
    PushBackMatcher(matchers, &EffectMatcher::IdIs, propertyVfxIds[index], false);
    immediate = 1;
    RemoveMatchingEffects(&matchers, true);
    immediate = 0;
    propertyVfxIds[index] = -1;
    if ((*properties.GetValueAddress())[index].Get() == currentVfxPropertyId)
    {
        currentVfxPropertyId = 200000;
        currentVfxPower = 0;
    }
    vf64();
}

// FUNCTION: 0x00757EB0
CCItem *CCItem::CreateFromTemplate(void *resref, void *tagStruct)
{
    CCItem *obj = new CCItem(-1, 0);
    if (obj->LoadTemplate(resref, false, 0))
    {
        if (static_cast<ECBase::ECString *>(tagStruct)->size() != 0)
        {
            int attr;
            CCModule *module = g_clientExoApp->GetModule();
            SmartData::Attribute<unsigned int> *base = &obj->CGameObject_data;
            attr = base->Get();
            CCObject *p = obj->AsObject();
            module->RemoveNamedSlot(&p->tagText, attr);
            obj->SetTag(tagStruct);
            attr = base->Get();
            p = obj->AsObject();
            module->SetNamedSlot(&p->tagText, attr);
        }
        return obj;
    }
    delete obj;
    return 0;
}

// FUNCTION: 0x00757FC0
void CCItem::BuildOnHitEvents(std::vector<CScriptEvent *> *param_1, unsigned int *param_2, unsigned int param_3)
{
    CCItem *self = this;
    _ReadWriteBarrier();
    C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
    unsigned int i = 0;
    if (table == 0)
    {
        return;
    }
    ECBase::ECDynArray<SmartData::Attribute<int> > *arr = self->properties.GetValueAddress();
    unsigned int count = arr->InlineSize();
    _ReadWriteBarrier();
    if (i >= count)
    {
        return;
    }
    do
    {
        int rowId = (*arr)[i].Get();
        unsigned int hit = 0;
        table->GetIntByRowId(rowId, 0x4fe5e973, (int *)&hit);
        if (hit == 2)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_ITEM_ONHIT;
            ev->creator = param_3;
            ev->SetObject(0, param_3);
            ev->SetInteger(0, rowId);
            ECBase::ECDynArray<SmartData::Attribute<int> > *arr2 =
                ((CCItem *volatile &)self)->propertyPowers.GetValueAddress();
            int pw = (*arr2)[i].Get();
            ev->SetInteger(1, pw);
            unsigned int obj = ((CCItem *volatile &)self)->CGameObject_data.Get();
            ev->SetObject(1, obj);
            ev->target = param_2[1];
            param_1->push_back(ev);
        }
        i++;
    } while (i < count);
}

// FUNCTION: 0x00758180
void CCItem::QueueOnHitEvents(unsigned int param_1, unsigned int param_2)
{
    ECBase::ECDynArray<CScriptEvent *> local(0);
    BuildOnHitEvents(&local, (unsigned int *)param_1, param_2);
    for (unsigned int i = 0; i < local.InlineSize(); ++i)
    {
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, CGameObject_data.Get(), CGameObject_data.Get(), 10, local[i]);
    }
    local.Clear(false);
    ECBase::ECDynArray<unsigned int> *arr = runeSlots.GetValueAddress();
    unsigned int count = arr->InlineSize();
    for (unsigned int k = 0; k < count; ++k)
    {
        CCItem *item = g_clientExoApp->GetItemById((*arr)[k]);
        if (item)
            item->QueueOnHitEvents(param_1, param_2);
    }
    vf64();
}

// FUNCTION: 0x007582C0
CCItem *CCItem::Clone()
{
    // The covariant override's body sits in slot 5 of the table at +0x18 and
    // receives that subobject's pointer; VC8 also emits the return-adjuster thunk
    // 0x00758330 in slot 1 of the table at +0x18.
    return new CCItem(*this);
}

// FUNCTION: 0x00758330 CCItem::Clone

// FUNCTION: 0x00758340
int CCItem::LoadFromStruct(void *sourceArg)
{
    Gff4::BlockRef *source = (Gff4::BlockRef *)sourceArg;
    struct
    {
        union {
            unsigned word;
            unsigned char byte;
            bool flag;
        } low;
        unsigned short pad4; // Spacing between the two address-taken defaults in the frame.
        unsigned char pad6;
        unsigned char byte;
    } defaults;
    struct
    {
        Gff4::BlockRef properties, runes, powers, vfx, effects;
    } lists;

    if (source->block)
    {
        CCObject::LoadFromStruct(source);
        defaults.byte = droppable;
        droppable = source->GetUInt8(Gff4::FieldId::SavegameItemDroppable, &defaults.byte) != 0;
        if (source->HasField(Gff4::FieldId::SavegameItemStealable))
        {
            defaults.byte = stealable;
            stealable = source->GetUInt8(Gff4::FieldId::SavegameItemStealable, &defaults.byte) != 0;
        }
        {
            unsigned oldSize = stackSize.Get();
            SetStackSize(source->GetRawDword(Gff4::FieldId::ItemStackSize, &oldSize));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemDamaged))
        {
            defaults.byte = static_cast<unsigned char>(damaged.Get());
            SetDamaged(source->GetUInt8(Gff4::FieldId::SavegameItemDamaged, &defaults.byte));
        }

        if (source->HasField(Gff4::FieldId::ItemAbilityID))
        {
            {
                unsigned oldAbility = abilityId.Get();
                SetAbilityId(source->GetRawDword(Gff4::FieldId::ItemAbilityID, &oldAbility));
            }
            source->GetStructFieldRef(&lists.properties, Gff4::FieldId::ItemProperties);
            source->GetStructFieldRef(&lists.powers, Gff4::FieldId::ItemPropertyPowers);
            source->GetStructFieldRef(&lists.effects, Gff4::FieldId::ItemPropertyEffectID);
            source->GetStructFieldRef(&lists.vfx, Gff4::FieldId::ItemPropertyVFXID);
            if (lists.properties.block && lists.powers.block)
            {
                PropertyArray *ids = properties.GetValueAddress();
                ids->Clear(false);
                properties.NotifyObservers();
                PropertyArray *powers = propertyPowers.GetValueAddress();
                powers->Clear(false);
                propertyPowers.NotifyObservers();
                propertyEffectIds.Clear(false);
                propertyVfxIds.Clear(false);

                unsigned count = lists.properties.GetListCount();
                static_cast<PropertyArrayReserve *>(ids)->ReserveIfLarger(count);
                static_cast<PropertyArrayReserve *>(powers)->ReserveIfLarger(count);
                propertyEffectIds.ReserveIfAboveSize(count);
                propertyVfxIds.ReserveIfAboveSize(count);
                for (unsigned i = 0; i < lists.properties.GetListCount(); ++i)
                {
                    unsigned property = lists.properties.GetListElementDword(i);
                    defaults.low.word = lists.powers.GetListElementDword(i);
                    unsigned effect = lists.effects.GetListElementDword(i);
                    unsigned vfx = lists.vfx.GetListElementDword(i);
                    AddProperty(property, defaults.low.word, effect, vfx);
                }
            }
        }

        if (source->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyID) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemCurrentVFXPropertyID))
        {
            currentVfxPropertyId = source->GetRawDword(Gff4::FieldId::SavegameItemCurrentVFXPropertyID,
                                                       (unsigned int *)&currentVfxPropertyId);
        }
        if (source->HasField(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower))
        {
            currentVfxPower = source->GetRawDword(Gff4::FieldId::SavegameItemCurrentVFXPropertyPower, &currentVfxPower);
        }
        recipeId.Set(ReadDword(source, Gff4::FieldId::ItemCraftingRecipeID, recipeId.Get(), defaults.low.word));
        if (source->HasField(Gff4::FieldId::ItemBaseCost))
        {
            baseCost = ReadDword(source, Gff4::FieldId::ItemBaseCost, baseCost, defaults.low.word);
        }
        cost.Set(ReadDword(source, Gff4::FieldId::ItemCost, cost.Get(), defaults.low.word));

        if (source->HasField(Gff4::FieldId::SavegameItemIrremovable))
        {
            SetIrremovable(ReadByte(source, Gff4::FieldId::SavegameItemIrremovable, 0, defaults.low));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemIndestructible))
        {
            SetIndestructible(ReadByte(source, Gff4::FieldId::SavegameItemIndestructible, 0, defaults.low));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemMaterialType))
        {
            SetMaterialType(ReadDword(source, Gff4::FieldId::SavegameItemMaterialType, 0, defaults.low.word));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemInfinite) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemInfinite))
        {
            infiniteStock.Set(ReadByte(source, Gff4::FieldId::SavegameItemInfinite, 0, defaults.low));
        }
        if (source->HasField(Gff4::FieldId::SavegameItemHeraldry) &&
            !source->IsFieldUnset(Gff4::FieldId::SavegameItemHeraldry))
        {
            defaults.low.word = 0;
            heraldry = source->GetUInt8(Gff4::FieldId::SavegameItemHeraldry, &defaults.low.byte);
        }

        Gff4::Field *field = (Gff4::Field *)source->GetField(Gff4::FieldId::ItemSubitemsResRefs);
        if (field && (field->typeWord & 0xFFFF) == 14)
        {
            source->GetStructFieldRef(&lists.runes, Gff4::FieldId::ItemSubitemsResRefs);
            if (lists.runes.block)
            {
                unsigned count = lists.runes.GetListCount();
                ECBase::ECDynArray<unsigned> *slots = runeSlots.GetValueAddress();
                unsigned size;
                if (!slots->RawFirst())
                {
                    size = 0;
                }
                else
                {
                    size = (unsigned)(slots->RawLast() - slots->RawFirst());
                }
                if (count > size)
                {
                    slots->resize(count, -1);
                }
                for (unsigned i = 0; i < count; ++i)
                {
                    ECBase::ECString name = lists.runes.GetListElementString(i);
                    if (name.size())
                    {
                        CCItem *rune = CreateItemFromTemplate(MakeResRef(&name), "");
                        if (rune)
                        {
                            rune->wsD = name;
                            int runeId = rune->CGameObject_data.Get();
                            *(unsigned int *)slots->At(i) = runeId;
                        }
                    }
                }
                runeSlots.NotifyObservers();
            }
        }

        if (g_clientExoApp->GetModule())
        {
            int objectId = CGameObject_data.Get();
            g_clientExoApp->GetModule()->SetNamedSlot(&tagText, objectId);
        }
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007589D0
int CCItem::CopyFrom(CCItem *src, int flag)
{
    if (src == 0)
    {
        return 0;
    }
    if (tagText.size() != 0)
        g_clientExoApp->GetModule()->RemoveNamedSlot(&this->tagText, CGameObject_data.Get());
    this->tagText = src->tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(&this->tagText, CGameObject_data.Get());
    this->nameAttribute = src->nameAttribute;
    this->wsA = src->wsA;
    unsigned char plotValue = src->plot;
    this->plot = plotValue;
    if (1 == flag)
        this->scriptVariables.CopyFrom(&src->scriptVariables);
    EffectList *source = src->effectList;
    EffectList *dst = this->effectList;
    if (source && dst)
    {
        ECBase::ECDynArray<CGameEffect *> *a = const_cast<ECBase::ECDynArray<CGameEffect *> *>(&source->GetEffects());
        for (unsigned int i = 0; i < a->size(); i++)
        {
            CGameEffect *effect = (*a)[i];
            if (effect && !effect->invalid)
                dst->AddEffect(new CGameEffect(*effect));
        }
    }
    this->wsB = src->wsB;
    this->wearerId = 0xffffffff;
    reserved4AC = src->reserved4AC;
    this->infiniteStock = src->infiniteStock;
    this->droppable = src->droppable;
    this->stealable = src->stealable;
    this->bodyTintMaskOverride = src->bodyTintMaskOverride;
    this->bodyTintOverride = src->bodyTintOverride;
    this->recipeId = src->recipeId;
    location = 0;
    SetBaseItem(src->baseItemRow);
    SetStackSize(src->stackSize.Get());
    SetMaterialType(src->materialType.Get());
    this->materialProgression = src->materialProgression;
    this->description = src->description;
    this->damaged = src->damaged;
    this->unique = src->unique;
    this->newlyAcquired = src->newlyAcquired;
    this->irremovable = src->irremovable;
    this->indestructible = src->indestructible;
    this->abilityId.Set(src->abilityId.Get());
    if (this->location)
        this->location->ReAddItem(this);
    vf64();
    this->cost = src->cost;
    this->baseCost = src->baseCost;
    this->storeFlag = src->storeFlag;
    this->invSubgroup = src->invSubgroup;
    this->properties = src->properties;
    this->propertyPowers = src->propertyPowers;
    ECBase::ECDynArray<SmartData::Attribute<int> > *props = GetPropArrayOpaque(this->properties);
    unsigned int n = props->InlineSize();
    ECBase::ECDynArray<int> &effs = this->propertyEffectIds;
    effs.Clear(false);
    ECBase::ECDynArray<int> &vfx = this->propertyVfxIds;
    vfx.Clear(false);
    effs.ReserveIfAboveSize(n);
    vfx.ReserveIfAboveSize(n);
    if (n > 0)
    {
        const int effectId = -1;
        const int vfxId = -1;
        for (unsigned int i = n; i > 0; --i)
        {
            PushBackInt(effs, effectId);
            PushBackInt(vfx, vfxId);
        }
    }
    RegisterDataTree();
    return 1;
}

// FUNCTION: 0x00758FD0
void CCItem::ApplyPropertyVfx(void *itemArg, int index, unsigned int propertyId, int power)
{
    CCItem *item = (CCItem *)itemArg;
    if (item->wearerId != 0xffffffff)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0)
        {
            if (creature->stealthMode != 0)
            {
                if (creature->InPartyByte())
                {
                    return;
                }
            }
            unsigned int rowId = propertyId;
            if (rowId != (unsigned int)item->currentVfxPropertyId)
            {
                unsigned char flag = 0;
                unsigned int base = item->baseItemRow;
                g_rules->GetBool(6, (unsigned short)base, 0x6e6f65b3, &flag);
                if ((unsigned int)power < item->currentVfxPower || flag != 0)
                {
                    this->SetPropertyVfxId(index, -1);
                    return;
                }
                C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
                int tmp = 0;
                table->GetIntByRowId(rowId, 0x4fe5e973, &tmp);
                propertyId = 0;
                table->GetIntByRowId(rowId, 0x9512145e, (int *)&propertyId);
                if (propertyId == 0)
                {
                    return;
                }
                CGameEffect *effect = new CGameEffect(4);
                if (effect == 0)
                {
                    return;
                }
                this->RemovePropertyVfx(item);
                effect->durationType = 4;
                effect->SetInteger(0, propertyId);
                effect->abilityId = rowId;
                int creatorId = item->CGameObject_data.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                item->AddEffect(effect);
                int id = effect->id;
                item->currentVfxPropertyId = rowId;
                item->currentVfxPower = power;
                this->SetPropertyVfxId(index, id);
            }
        }
    }
}

// FUNCTION: 0x00759190
void CCItem::ApplyProperty(CCObject *target, CCObject *item, int index)
{
    unsigned int propertyId = (*properties.GetValueAddress())[index].Get();
    C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
    int applyType = 0;
    table->GetIntByRowId(propertyId, 0x4fe5e973, &applyType);
    switch (applyType)
    {
    case 1: {
        int effectId = -1;
        int effectType = 0;
        table->GetIntByRowId(propertyId, 0x3ba07a8a, &effectType);
        if (effectType != 0)
        {
            CGameEffect *effect = new CGameEffect(effectType);
            effect->SetCreator(item->CGameObject_data.Get());
            effect->durationType = 4;
            float f0 = 0.0f;
            float f1 = 0.0f;
            int i0 = 0;
            int i1 = 0;
            table->GetIntByRowId(propertyId, 0xa3630beb, &i0);
            table->GetIntByRowId(propertyId, 0xba783aaa, &i1);
            table->GetFloatByRowId(propertyId, 0x861984a9, &f0);
            table->GetFloatByRowId(propertyId, 0x9f02b5e8, &f1);
            ECBase::ECString str;
            table->GetStringByRowId(propertyId, 0x36001b03, &str);
            unsigned int crc = str.ToLowerAscii().Crc32();
            if (crc == 0x861984a9)
            {
                f0 *= (float)static_cast<SmartData::Attribute<int> *>(propertyPowers.GetValueAddress()->GetAt(index))
                          ->Get();
            }
            else if (crc == 0x9f02b5e8)
            {
                f1 *= (float)static_cast<SmartData::Attribute<int> *>(propertyPowers.GetValueAddress()->GetAt(index))
                          ->Get();
            }
            effect->SetInteger(0, i0);
            effect->SetInteger(1, i1);
            effect->SetFloat(0, f0);
            effect->SetFloat(1, f1);
            target->AddEffect(effect);
            effectId = effect->id;
        }
        SetPropertyEffectId(index, effectId);
        int vfxId = -1;
        int vfxType = 0;
        table->GetIntByRowId(propertyId, 0x9512145e, &vfxType);
        if (vfxType != 0)
        {
            CGameEffect *vfxEffect = new CGameEffect(4);
            if (vfxEffect != 0)
            {
                vfxEffect->durationType = 4;
                vfxEffect->SetInteger(0, vfxType);
                vfxEffect->abilityId = propertyId;
                CGameEffect::SetCreatorFromObjectId(vfxEffect, item->CGameObject_data.Get());
                AddEffect(vfxEffect);
                vfxId = vfxEffect->id;
            }
        }
        SetPropertyVfxId(index, vfxId);
        break;
    }
    case 2: {
        ApplyPropertyVfx(item, index, propertyId, (*propertyPowers.GetValueAddress())[index].Get());
        break;
    }
    }
    vf64();
}

// FUNCTION: 0x007595A0
bool __cdecl CCItem::CreateItemsFromTemplate(void *resref, void *tag, int stackSize, std::vector<CCItem *> *outItems)
{
    CCItem *item = CreateFromTemplate(resref, tag);
    {
        CCItem *local = item;
        if (item == 0)
            return false;
        outItems->push_back(local);
    }
    if (stackSize > 1)
    {
        if (item->IsStackable())
        {
            CCItem *cur = item;
            while (0 < stackSize)
            {
                if (stackSize <= item->GetMaxStackSize())
                {
                    cur->SetStackSize(stackSize);
                    break;
                }
                cur->SetStackSize(item->GetMaxStackSize());
                stackSize -= item->GetMaxStackSize();
                cur = new CCItem(*item);
                cur->CopyFrom(item, 0);
                outItems->push_back(cur);
            }
        }
        else
        {
            for (int i = 1; i < stackSize; ++i)
            {
                CCItem *const &copy = new CCItem(*item);
                copy->CopyFrom(item, 0);
                outItems->push_back(copy);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00759740
CCItem *CCItem::SplitOff(int count)
{
    if (infiniteStock.Get())
    {
        CCItem *split = new CCItem(*this);
        split->CopyFrom(this, 0);
        split->SetStackSize(count);
        this->vf64();
        return split;
    }
    if (count > 0)
    {
        if (count < stackSize.Get())
        {
            CCItem *split = new CCItem(*this);
            split->CopyFrom(this, 0);
            SetStackSize(stackSize.Get() - count);
            split->SetStackSize(count);
            this->vf64();
            return split;
        }
    }
    return 0;
}

// FUNCTION: 0x00759880
bool CCItem::ApplyLastOnHitPropertyVfx(CCItem *outer_item)
{
    ECBase::ECDynArray<SmartData::Attribute<int> > *propertyArray;
    C2DASource *table;
    bool applied;

    int propertyType;
    table = g_rules->gdaStore->FindTable(0x6b);
    propertyArray = properties.GetValueAddress();
    _ReadWriteBarrier();
    ECBase::ECDynArray<SmartData::Attribute<int> > *savedProperties = propertyArray;
    int propertyCount = propertyArray->InlineSize();
    applied = false;
    unsigned int index = propertyCount - 1;
    if ((int)index >= 0)
    {
        while ((int)index >= 0)
        {
            if (applied)
                break;
            propertyType = 0;
            unsigned int propertyId = (*propertyArray)[index].Get();
            table->GetIntByRowId(propertyId, 0x4fe5e973, &propertyType);
            switch (propertyType)
            {
            case 2: {
                propertyArray = propertyPowers.GetValueAddress();
                _ReadWriteBarrier();
                int power = (*propertyArray)[index].Get();
                _ReadWriteBarrier();
                ApplyPropertyVfx(outer_item, index, propertyId, power);
                applied = true;
                propertyArray = savedProperties;
                break;
            }
            }
            --index;
        }
    }
    if (!applied)
    {
        ECBase::ECDynArray<unsigned int> *runeArray = runeSlots.GetValueAddress();
        _ReadWriteBarrier();
        int runeCount = runeArray->InlineSize();
        unsigned int runeIndex = 0;
        for (; (int)runeIndex < runeCount && !applied;)
        {
            unsigned int *slot = &(*runeArray)[runeIndex];
            CCItem *rune = g_clientExoApp->GetItemById(*slot);
            if (rune != 0)
                applied = rune->ApplyLastOnHitPropertyVfx(outer_item);
            ++runeIndex;
        }
    }
    return applied;
}

// FUNCTION: 0x00759A40
void CCItem::ApplyProperties(CCObject *wearer, CCObject *outer_item)
{
    unsigned int i = 0;
    ECBase::ECDynArray<SmartData::Attribute<int> > *attr = properties.GetValueAddress();
    for (; i < attr->InlineSize(); ++i)
    {
        ApplyProperty(wearer, outer_item, (int)i);
    }

    unsigned long j = 0;
    for (; j < runeSlots.GetValueAddress()->InlineSize(); ++j)
    {
        ECBase::ECDynArray<unsigned int> *rs = runeSlots.GetValueAddress();
        unsigned int *first = rs->RawFirst();
        _ReadBarrier();
        unsigned int &id = (j < (first == 0 ? 0u : (unsigned int)(rs->RawLast() - first)))
                               ? (_ReadBarrier(), first[j])
                               : ECBase::ECDynArray<unsigned int>::s_default;
        CClientExoApp *app = g_clientExoApp;
        CCItem *item = app->GetItemById(id);
        if (item != 0)
            item->ApplyProperties(wearer, outer_item);
    }

    vf64();
}

// FUNCTION: 0x00759B00
bool CCItem::HandleMessage_AttachRuneToItemMessage(AttachRuneToItemMessage *msg)
{
    unsigned int slot = msg->slotIndex;
    bool success = false;
    ECBase::ECDynArray<unsigned int> *slots = runeSlots.GetValueAddress();
    CCCreature *creature;
    GetWearer(wearerId, creature);
    if (slot < slots->size() && *&(*slots)[slot] == ~0u)
    {
        CCItem *item = g_clientExoApp->GetItemById(msg->runeItemId);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success == 1)
        {
            CCCreature *c = creature;
            if (c != 0)
            {
                RemoveCreatedEffects(c, 0xffffffff);
            }
            *static_cast<unsigned int *>(slots->At(msg->slotIndex)) = msg->runeItemId;
            if (c != 0)
            {
                ApplyProperties(c, this);
            }
            RecalculateCost();
            success = true;
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return success;
}

struct ItemInventoryFlagsGuard
{
    unsigned int saved;
    __forceinline ItemInventoryFlagsGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~ItemInventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00759C60
bool CCItem::HandleMessage_DetachRuneFromItemMessage(DetachRuneFromItemMessage *msg)
{
    unsigned int slot = msg->slotIndex;
    bool result = false;
    CCCreature *creature;
    GetWearer(wearerId, creature);
    ECBase::ECDynArray<unsigned int> *runes = runeSlots.GetValueAddress();
    if (slot < runes->size() && *&(*runes)[slot] != ~0u)
    {
        CCItem *item = g_clientExoApp->GetItemById((*runes)[msg->slotIndex]);
        if (item != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
            {
                if (g_clientExoApp->GetParty()->inventory != 0)
                {
                    ItemInventoryFlagsGuard flags(0x14);
                    {
                        ItemLocation *dest = g_clientExoApp->GetParty()->inventory;
                        ItemMove move = ItemLocation::AddItemTo(item, dest);
                        if (move.success == 1)
                        {
                            if (creature != 0)
                            {
                                RemoveCreatedEffects(creature, 0xffffffff);
                            }
                            *static_cast<unsigned int *>(runes->At(msg->slotIndex)) = 0xffffffff;
                            if (creature != 0)
                            {
                                ApplyProperties(creature, this);
                            }
                            RecalculateCost();
                            result = true;
                        }
                    }
                }
            }
        }
    }
    runeSlots.NotifyObservers();
    vf64();
    return result;
}

// FUNCTION: 0x00759E50
void CCItem::RegisterHandler_AttachRuneToItemMessage()
{
    AttachRuneHandler *h;
    void *mem = ::operator new(0x10);
    if (mem != 0)
    {
        h = new (mem) AttachRuneHandler;
    }
    else
    {
        h = 0;
    }
    if (!(AttachRuneToItemMessage::GetType::s_guard & 1))
    {
        AttachRuneToItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AttachRuneToItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &AttachRuneToItemMessage::s_classInfo, h);
}

// FUNCTION: 0x00759ED0
void CCItem::RegisterHandler_DetachRuneFromItemMessage()
{
    DetachRuneHandler *h = new DetachRuneHandler();
    if (!(DetachRuneFromItemMessage::GetType::s_guard & 1))
    {
        DetachRuneFromItemMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DetachRuneFromItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DetachRuneFromItemMessage::s_classInfo, h);
}

// FUNCTION: 0x00759F50
void CCItem::RegisterMessageHandlers()
{
    CCItem *self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_RepairItemMessage();
    self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_AttachRuneToItemMessage();
    self = (CCItem *)MessageRegistry::Get();
    self->RegisterHandler_DetachRuneFromItemMessage();
}

// FUNCTION: 0x00759F80
void CCItem::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CCItem::RegisterMessageHandlers();
    }
}

MapWithDescriptor DAT_00c36eb8((LocString()));
MapWithDescriptor DAT_00c36ef0((LocString()));
MapWithDescriptor DAT_00c36f28((LocString()));
MapWithDescriptor DAT_00c36f60((LocString()));

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c36fb0 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c36fa8 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$ieq")
static ECBase::ECString DAT_00c37040[7] = {L"<chest>",          L"GlovesM1", L"BootsM1", L"<main_weapon>",
                                           L"<offhand_weapon>", L"HelmetM1", L"CloakM1"};
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$ich")
static ECBase::ECString DAT_00c36fd0[3] = {L"ArmorM1", L"RobeM1", "ClothesM1"};
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$ihd")
static ECBase::ECString DAT_00c37108[6] = {L"FaceM1", L"EyesM1", L"HairM1", L"BeardM1", L"NeckM1", L"LashesM1"};
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$ipd")
static ECBase::ECString DAT_00c37024(L"paperdoll");
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$ipl")
static ECBase::ECString DAT_00c36fb4(L"player");
#pragma bss_seg(pop)

// FUNCTION: 0x00AD2230 `dynamic initializer for 'DAT_00c36eb8''
// FUNCTION: 0x00AD2260 `dynamic initializer for 'DAT_00c36ef0''
// FUNCTION: 0x00AD2290 `dynamic initializer for 'DAT_00c36f28''
// FUNCTION: 0x00AD22C0 `dynamic initializer for 'DAT_00c36f60''
// FUNCTION: 0x00AD22F0 `dynamic initializer for 'DAT_00c36fb0''
// FUNCTION: 0x00AD2300 `dynamic initializer for 'DAT_00c36fa8''
// FUNCTION: 0x00AD2310 `dynamic initializer for 'DAT_00c37040''
// FUNCTION: 0x00AD23E0 `dynamic initializer for 'DAT_00c36fd0''
// FUNCTION: 0x00AD2460 `dynamic initializer for 'DAT_00c37108''
// FUNCTION: 0x00AD2520 `dynamic initializer for 'DAT_00c37024''
// FUNCTION: 0x00AD2540 `dynamic initializer for 'DAT_00c36fb4''
// FUNCTION: 0x00AD7A40 `dynamic atexit destructor for 'DAT_00c36eb8''
// FUNCTION: 0x00AD7A50 `dynamic atexit destructor for 'DAT_00c36ef0''
// FUNCTION: 0x00AD7A60 `dynamic atexit destructor for 'DAT_00c36f28''
// FUNCTION: 0x00AD7A70 `dynamic atexit destructor for 'DAT_00c36f60''
// FUNCTION: 0x00AD7A80 `dynamic atexit destructor for 'DAT_00c37040''
// FUNCTION: 0x00AD7AA0 `dynamic atexit destructor for 'DAT_00c36fd0''
// FUNCTION: 0x00AD7AC0 `dynamic atexit destructor for 'DAT_00c37108''
// FUNCTION: 0x00AD7AE0 `dynamic atexit destructor for 'DAT_00c37024''
// FUNCTION: 0x00AD7AF0 `dynamic atexit destructor for 'DAT_00c36fb4''
