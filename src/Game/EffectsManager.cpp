// The original translation unit of the object 0x0079F110..0x007A1AE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define DAO_ANIMBASE_CLASS_DECLARED
#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)

#include "CCVisualEffect.h"
#include "EffectsManager.h"
#include "CClientExoApp.h"
#include "SEffectsHolder.h"
#include "EffectsHolder.h"
#include "AIMaster.h"
#include "GameModeController.h"
#include "CameraControllerExplore.h"
#include "ECBase/ECDynArray.h"
#include "dao_vc8_intrin.h"
#include "CDataArrays.h"
#include "CClientOptions.h"
#include "VfxManager.h"
#include "CGameObject.h"
#include "VisualEffectParams.h"
#include "CCAreaOfEffectObject.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "GdaTables.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
#include "EffectVectorStorage.h"
#include "CSCommandHandler.h"
#include "CCParty.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CCObject.h"
#include "CRules.h"
#include "AnimBase.h"
#include "Game/ScriptConstants.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace
{
// Effect types with dedicated apply and remove handlers.
enum EffectType
{
    EffectTypeInteractiveMarker = 2,
    EffectTypeVisual = 4,
    EffectTypeAreaOfEffect = 5,
    EffectTypeCameraShake = 6,
    EffectTypeDeath = 7,
    EffectTypeParalyze = 8,
    EffectTypeAlpha = 10,
};

} // namespace

extern CClientOptions *g_ClientOptions;

namespace
{
struct ScopedEffectVisualParams : VisualEffectParams
{
    __forceinline ScopedEffectVisualParams()
    {
        scale = 1.0f;
        f0 = 0;
        owner = -1;
        tint = 0;
    }
    __forceinline ~ScopedEffectVisualParams()
    {
        ReleaseTint();
    }
};

} // namespace

class DeathRemoveMatchers : public EffectMatcherVector
{
  public:
    __forceinline DeathRemoveMatchers(EffectMatcher &matcher, EffectMatcher::Predicate fn, int value, bool flag)
        : EffectMatcherVector(0)
    {
        matcher.fn = (void *)fn;
        matcher.arg = value;
        matcher.flag = flag;
        push_back(matcher);
    }
};

#include "Gff4/BlockRef.h"
#include <intrin.h>
#include "CGameEffect.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include <stddef.h>

template __declspec(noinline) bool std::vector<void *>::empty() const;

template __declspec(noinline) std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

class EffectIndices : public std::vector<unsigned>
{
  public:
    __forceinline unsigned &operator[](unsigned i)
    {
        unsigned count = _Myfirst ? unsigned(_Mylast - _Myfirst) : 0;
        if (i < count)
            _ReadWriteBarrier();
        else
            _ReadWriteBarrier();
        return _Myfirst[i];
    }
};

class MatcherPattern : public EffectMatcherVector
{
  public:
    __forceinline MatcherPattern(EffectMatcher &m, void *f, int a, bool b) : EffectMatcherVector(0)
    {
        m.fn = f;
        m.arg = a;
        m.flag = b;
        push_back(m);
    }
};

class EffectTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int GetTargetState();
    virtual bool vf68();
};

class AbilityMatchers : public EffectMatcherVector
{
  public:
    __forceinline AbilityMatchers(EffectMatcher &r) : EffectMatcherVector(0)
    {
        r.fn = (void *)&EffectMatcher::AbilityIs;
        r.arg = 0;
        r.flag = true;
        push_back(r);
    }
    ~AbilityMatchers()
    {
    }
};

namespace
{
typedef EffectsHolder StdLayoutClass0;

typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];

typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];

} // namespace

#include "CCArea.h"

struct VisualEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline VisualEffectMatchers() : matchers(0)
    {
        EffectMatcher matcher;
        matcher.fn = (void *)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers.push_back(matcher);
    }
    ~VisualEffectMatchers()
    {
    }
};

struct DeathEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline DeathEffectMatchers() : matchers(0)
    {
        EffectMatcher desc;
        desc.fn = (void *)EffectMatcher::DurationTypeIs;
        desc.arg = 6;
        desc.flag = 0;
        matchers.push_back(desc);
    }
    ~DeathEffectMatchers() throw()
    {
    }
};

struct IdMatchers : public EffectMatcherVector
{
    __forceinline IdMatchers(int effectId) : EffectMatcherVector(0)
    {
        push_back(EffectMatcher(effectId));
    }
};

#include "ScriptCommand.h"
#include "Gff4/RootedFile.h"
#include "CResGFF.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#undef GetObject
#include "Gff4/FieldIds.h"

extern CRules *g_rules;

bool IsLogSuppressed();

static __forceinline void AddSaveField(Gff4::Template &schema, unsigned int id, unsigned int value)
{
    schema.AddField(id, value);
}

#include <math.h>
#include <xmmintrin.h>
#include <dao_x87.h>
#include <new>
#include <vector>
#include <xutility>
#ifdef GetObject
#undef GetObject
#endif
#include "CCModule.h"
#include "CAppearance.h"
#include "CSSubActionHandler.h"
#include "CSubActionController.h"
#include "SubAction.h"
#include "SubActionPool.h"
#include "SubActionProgress.h"
#include "SubActions.h"
#include "Abilities.h"
#include "ClampedUnitFloat.h"
#include "FormPackage.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCCombatData.h"
#include "StringPairEntry.h"
#include "WeaponSetRecord.h"
#include "CCPlaceable.h"
#include "CCItem.h"
#include "CCPlayer.h"
#include "CSAreaList.h"
#include "Combat.h"
#include "CombatAnimPicker.h"
#include "CombatAnimTable.h"
#include "Command.h"
#include "MovementPath.h"
#include "MovementParameters.h"
#include "MovementController.h"
#include "MoveUpdateFrame.h"
#include "ArrivalPoint.h"
#include "GameModeLoadingData.h"
#include "GameMode.h"
#include "GameModeDialog.h"
#include "ItemMove.h"
#include "ItemPossessor.h"
#include "AnimationPlacement.h"
#include "DeathblowParams.h"
#include "Angle.h"
#include "NameRegistry.h"
#include "AnimBase/ClipEventsEntry.h"
#undef DAO_ANIMBASE_CLASS_DECLARED
#include "Pathfinding/World.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "AppearanceCache.h"
#include "Geometry.h"

template __declspec(noinline)
CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int); // out of line in the exe (0x0062F560)

template __declspec(noinline) std::vector<unsigned int>::vector(size_type);

template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &value);

int __cdecl RandomSymmetric(int n);

unsigned int __cdecl RandomBelow(unsigned int param_1);

int __fastcall ControlledCreatureId(CCParty *party);

extern const float DAT_00B21168;

inline CSubActionController::~CSubActionController()
{
}

// Local stack-frame and vector layout helpers (not game classes)
struct __declspec(align(16)) JumpVectors
{
    Math::Vector4f facing, pos, outPos, d;
    Math::Vector4f scaleDefault, normalPlaceable, scaleCreature, nearest;
    Math::Vector4f normalCreature, normalDefault;
};

struct __declspec(align(16)) AlignedVec4
{
    float x, y, z, w;
};

struct PlainVec3
{
    float x, y, z;
};

struct __declspec(align(16)) JumpLocals
{
    PlainVec3 out;
    int padding[4];
    int flag;
    AlignedVec4 a0, a1, d;
};

struct EffectBuf
{
    int pad[9];
    float f24;
    unsigned char b28;
};

__declspec(align(16)) struct ClipPlacement
{
    unsigned char b00;
    unsigned char b01;
    unsigned short pad02;
    int i04;
    int i08;
    int i0c;
    float f10;
    float f14;
    float f18;
    int i1c;
    float f20;
    float f24;
    unsigned char b28;
};

struct ClipArgs
{
    int partner;          // 0x00
    unsigned char holder; // 0x04
    unsigned char p5, p6, p7;
    int tableId;         // 0x08
    int rowId;           // 0x0c
    unsigned char zeroB; // 0x10
    unsigned char p11, p12, p13;
    float f2;                                 // 0x14
    float f0;                                 // 0x18
    int pad1C;                                // 0x1c
    __declspec(align(16)) Math::Vector4f vec; // 0x20
    unsigned char b1;                         // 0x30
    unsigned char b2;                         // 0x31
    unsigned char p32, p33;
    int reserved34; // 0x34
    float zf;       // 0x38
};

struct __declspec(align(16)) FlyLocation
{
    Math::Vector4f pos, dir;
    int area;
    __forceinline void Set(const Math::Vector4f &p, const Math::Vector4f &d, int a)
    {
        *(__m128 *)&pos = *(__m128 *)&p;
        *(__m128 *)&dir = *(__m128 *)&d;
        area = a;
    }
};

struct __declspec(align(16)) BandState
{
    float outerRange;
    float innerRange;
    CCCreature *creature;
    CSSubActionHandler *self;
};

struct __declspec(align(16)) ZeroVec4
{
    float x, y, z, w;
    ZeroVec4() : x(0), y(0), z(0)
    {
    }
};

typedef unsigned int ColumnId;

typedef std::vector<unsigned int> CombatColumns;

class ColumnInsertion : public CombatColumns
{
  public:
    static __forceinline void Append(CombatColumns &columns, const ColumnId &value)
    {
        ColumnInsertion &c = static_cast<ColumnInsertion &>(columns);
        unsigned int size = c._Myfirst ? (unsigned int)(c._Mylast - c._Myfirst) : 0u;
        unsigned int capacity = c._Myfirst ? (unsigned int)(c._Myend - c._Myfirst) : 0u;
        if (size < capacity)
        {
            ColumnId *next = c._Mylast;
            *next++ = value;
            c._Mylast = next;
        }
        else
        {
            c.insert(c.end(), value);
        }
    }
};

struct MoveUpdateSnap
{
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    int delta;
    CCArea *area;
    CCObject *target;
};

static __forceinline void InitializeCombatProgress(CSSubActionHandler *self, ColumnId value)
{
    int idx = self->progressTypes.IndexOf(value);
    if (idx == -1)
    {
        self->progressTypes.push_back(value);
    }

    CombatColumns thirdColumns(0);
    CombatColumns firstColumns(0);
    CombatColumns secondColumns(0);
    value = 0xe4d64bce;
    ColumnInsertion::Append(secondColumns, value);
    value = 0x1de44006;
    ColumnInsertion::Append(firstColumns, value);
    self->combatAnimPicker.Load(0x68, &firstColumns, &secondColumns, &thirdColumns);
}

#include "CResRef.h"
#include "AnimationEvent.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "CurrentActionQueue.h"
#include "ClientAIMaster.h"
#include "ResRef.h"
#include "GameModeDialogData.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "CVirtualMachine.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "GraphicsStructures/Object.h"
#include "CAmbientDialogManager.h"
#include "FloatyLayer.h"
#include "ObjectMap.h"
#include "CGameObjectArray.h"
#include "EventListener.h"
#include "CProjectile.h"
#include "ItemRepository.h"
#include "Journal.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <stdlib.h>
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include <float.h>

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

#include "World.h"
#include "WideStringStream.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"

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

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;

template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

class Commands
{
  public:
    int Start(void *a, void *b); // 0x0064A500
    void End(int a);             // 0x0064A510
};

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CClientExoApp *g_clientExoApp;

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

// From src/Game/0x0079F110_EffectsManager_MarkStaticsInitialized.cpp
// FUNCTION: 0x0079F110
void EffectsManager::MarkStaticsInitialized()
{
    if (s_staticsInitialized != true)
    {
        s_staticsInitialized = true;
    }
}

// From src/Game/0x0079F120_EffectsManager_EffectsManager.cpp
// FUNCTION: 0x0079F120
EffectsManager::EffectsManager()
{
    MarkStaticsInitialized();
    applyHandlers = 0;
    removeHandlers = 0;
}

// FUNCTION: 0x0079F140
EffectsManager::~EffectsManager()
{
    if (applyHandlers != 0)
    {
        ::operator delete(applyHandlers);
        applyHandlers = 0;
    }
    if (removeHandlers != 0)
    {
        ::operator delete(removeHandlers);
        removeHandlers = 0;
    }
}

// From src/Game/0x0079F180_EffectsHolder_TryStartEffectAnimation.cpp
// FUNCTION: 0x0079F180
bool EffectsHolder::TryStartEffectAnimation(EffectsHolder *holder, CGameEffect *effect)
{
    bool result = false;
    EffectList *s = holder->vf04();
    if (s)
    {
        CGameEffect *top = s->GetDword_0x0();
        if (!top || top->GetAnimationPriority() <= effect->GetAnimationPriority())
        {
            if (effect->IsSync())
                result = ((EffectTarget *)holder)->vf68();
        }
    }
    return result;
}

// FUNCTION: 0x0079F1E0
void __cdecl EffectsHolder::AddEffectList(void *unused, void *builder)
{
    AddEffectListField(unused, builder);
}

// FUNCTION: 0x0079F1F0
bool EffectsHolder::HasEffectList(void *saveStruct)
{
    return HasEffectListField(saveStruct);
}

// From src/Game/0x0079F200_SEffectsHolder_WriteToSave.cpp
// FUNCTION: 0x0079F200
void SEffectsHolder::WriteToSave(void *saveStruct)
{
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        list->WriteToSave(saveStruct);
    }
}

// From src/Game/0x0079F220_SEffectsHolder_ReadFromSave.cpp
// FUNCTION: 0x0079F220
void SEffectsHolder::ReadFromSave(void *a, void *b, void *c)
{
    EffectList *list = GetEffectList();
    if (list)
    {
        list->ReadFromSave(a, b, c);
    }
}

// From src/Game/0x0079F240_EffectsHolder_GetTopEffectAnimation.cpp
// FUNCTION: 0x0079F240
unsigned int EffectsHolder::GetTopEffectAnimation()
{
    unsigned int r = 0;
    EffectList *p = vf04();
    if (p != 0)
    {
        CGameEffect *q = p->GetDword_0x0();
        if (q != 0)
        {
            r = q->GetAnimation();
        }
    }
    return r;
}

// From src/Game/0x0079F270_EffectsHolder_GetTopEffectAnimationPriority.cpp
// FUNCTION: 0x0079F270
int EffectsHolder::GetTopEffectAnimationPriority()
{
    int prio = 0;
    EffectList *p = this->vf04();
    if (p)
    {
        CGameEffect *e = p->GetDword_0x0();
        if (e)
        {
            prio = e->GetAnimationPriority();
        }
    }
    return prio;
}

// FUNCTION: 0x0079F2A0
void CGameEffect::AddElapsed(int delta)
{
    elapsed = (duration < elapsed + delta) ? duration : elapsed + delta;
}

// FUNCTION: 0x0079F2C0
bool __stdcall EffectMatcher::IsSync(CGameEffect *effect, int)
{
    return effect->IsSync() == true;
}

// FUNCTION: 0x0079F2E0
bool __stdcall EffectMatcher::EngineFlagIs(CGameEffect *effect, int flagIndex)
{
    return effect->engineParams.GetFlag(flagIndex) == 1;
}

// FUNCTION: 0x0079F300
int EffectsManager::ApplyCameraShake(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0 && effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
    {
        holder->ApplyCameraShake(effect);
        return 0;
    }
    return 1;
}

// From src/Game/0x0079F330_EffectsManager_IsVisualUnstarted.cpp
// FUNCTION: 0x0079F330
bool EffectsManager::IsVisualUnstarted(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect->vfxHandle != -1)
    {
        CCVisualEffect *v = VfxManager::Get()->Find(effect->vfxHandle);
        if (v != 0)
        {
            return v->phase == 0;
        }
        effect->vfxHandle = holder->CreateVisualForEffect(effect);
    }
    return false;
}

// FUNCTION: 0x0079F380
int EffectsManager::IsHeldOrNonVisualEffect(CGameEffect *effect)
{
    int type = effect->effectType;
    bool isOne = effect->engineParams.GetFlag(5) == 1;
    if (type == EffectTypeVisual && !isOne)
    {
        return 0;
    }
    return 1;
}

// From src/Game/0x0079F3B0_EffectsManager_StartHeldVisualCallback.cpp
// FUNCTION: 0x0079F3B0
int EffectsManager::StartHeldVisualCallback(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (effect->engineParams.GetInteger(2) != 0)
        {
            if (effect->engineParams.GetInteger(5) == 1)
            {
                VfxManager::Get()->StartHeldEffect(effect->vfxHandle);
                effect->engineParams.SetInteger(5, 0);
            }
        }
    }
    return 3;
}

// FUNCTION: 0x0079F410
void __cdecl CGameEffect::SetCreatorFromObjectId(CGameEffect *effect, int creatorId)
{
    CCObject *obj = g_clientExoApp->GetObjectById(creatorId);
    if (obj != 0)
    {
        if (obj->AsAreaOfEffectObject() != 0)
        {
            creatorId = obj->AsAreaOfEffectObject()->creatorId;
        }
    }
    effect->SetCreator(creatorId);
}

// From src/Game/0x0079F460_SEffectsHolder_SEffectsHolder.cpp
// FUNCTION: 0x0079F460
SEffectsHolder::SEffectsHolder()
{
    notify = 1;
    immediate = 0;
}

// From src/Game/0x0079F480_EffectsManager_Get.cpp
// FUNCTION: 0x0079F480
void *EffectsManager::Get()
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai != 0)
    {
        return ai->effectsManager;
    }
    return 0;
}

// From src/Game/0x0079F4A0_SEffectsHolder_HasTopDeathEffect.cpp
// FUNCTION: 0x0079F4A0
bool SEffectsHolder::HasTopDeathEffect(bool requireFlag3)
{
    CGameEffect *e = vf04()->GetDword_0x0();
    bool result = false;
    if (e != 0)
    {
        result = (e->durationType == 6 && e->invalid == 0);
        if (result && requireFlag3)
        {
            result = (e->engineParams.GetFlag(3) == 1);
        }
    }
    return result;
}

// FUNCTION: 0x0079F4F0
bool SEffectsHolder::IsHolderCreator(CGameEffect *effect)
{
    int c = effect->creatorId;
    return c == (int)Get();
}

// FUNCTION: 0x0079F510
int SEffectsHolder::SyncPartner(CGameEffect *effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return effect->GetObject(1);
}

// FUNCTION: 0x0079F540
void CGameObject::GetVisualParams(CGameEffect *self, VisualEffectParams *param_2, int *param_3)
{
    CDataArrays *a = &self->engineParams;
    if (a->GetInteger(4) != 0)
    {
        float local[4];
        float w = 1.0f;
        void *t = ((Math::VectorUA4f *)local)->SetFromVector3W((const float *)a->GetVector(3), w);
        param_2->SetTint(t);
    }
    float s = a->GetFloat(3);
    param_2->scale = s;
    if (s < 0.000001f)
    {
        param_2->scale = 1.0f;
    }
    param_2->f0 = a->GetInteger(2);
    *param_3 = a->GetInteger(5);
}

// FUNCTION: 0x0079F5D0
void EffectsManager::ForEachMatchingEffect(SEffectsHolder *holder, EffectMatcherVector *filter,
                                           int (EffectsManager::*callback)(SEffectsHolder *, CGameEffect *))
{
    EffectList *list = holder->GetEffectList();
    if (list == 0)
    {
        return;
    }

    bool changed = false;
    ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
    for (unsigned i = 0; i < effects.size(); i++)
    {
        CGameEffect *effect = effects[i];
        if (effect != 0 && filter->MatchesAll(effect) && (this->*callback)(holder, effect) == 1)
        {
            list->RemoveEffect(reinterpret_cast<void **>(&effect));
            changed = true;
        }
    }
    if (changed)
    {
        holder->MarkEffectsDirty();
    }
}

// From src/Game/0x0079F6C0_SEffectsHolder_HasEffectOfType.cpp
// FUNCTION: 0x0079F6C0
bool SEffectsHolder::HasEffectOfType(int type)
{
    EffectMatcherVector matchers(0);
    matchers.push_back(EffectMatcher(EffectMatcher::TypeIs, type, 0));
    ECBase::ECDynArray<void *> pattern(0);
    if (this->GetEffectList() != 0)
    {
        ((EffectList *)this->GetEffectList())->CollectEffectsMatchingPattern(&pattern, &matchers);
    }
    return pattern.InlineSize() > 0;
}

// FUNCTION: 0x0079F7A0
void EffectsManager::SelectTopEffectVisual(SEffectsHolder *holder, CGameEffect *effect, bool flag)
{
    EffectList *list = holder->GetEffectList();

    if (list != 0)
    {
        ECBase::ECDynArray<CGameEffect *> matches(0);
        CGameEffect *found;
        EffectMatcherVector filter(EffectMatcher::VfxIs, 0, true);
        filter.push_back(EffectMatcher(EffectMatcher::InvalidWordIs, 0, false));
        if (effect && !flag)
        {
            filter.push_back(EffectMatcher(EffectMatcher::IdIs, effect->id, true));
        }
        list->CollectEffectsMatchingPattern(&matches, &filter);

        found = 0;
        int best = 0;
        if (effect && flag)
        {
            best = CCVisualEffect::GetRowPriority(effect->engineParams.GetInteger(2));
        }

        for (unsigned int i = 0; i < matches.size(); ++i)
        {
            CGameEffect *row = matches[i];
            if (row != 0)
            {
                int pri = CCVisualEffect::GetRowPriority(row->engineParams.GetInteger(2));
                if (pri > best)
                {
                    found = row;
                    best = pri;
                }
            }
        }

        if (found != 0)
        {
            // The original passes the manager as the receiver of this call.
            typedef void(__thiscall * ApplyRemoteMaterial)(VfxManager *, unsigned int);
            ApplyRemoteMaterial apply = reinterpret_cast<ApplyRemoteMaterial>(&VfxManager::ApplyRemoteMaterial);
            apply(VfxManager::Get(), found->vfxHandle);
        }
    }
}

// From src/Game/0x0079F910_EffectsManager_GetEffectFloatProduct.cpp
// FUNCTION: 0x0079F910
float EffectsManager::GetEffectFloatProduct(SEffectsHolder *holder, int type, float initial, int excludedId)
{
    EffectList *list = holder->GetEffectList();
    if (list != 0)
    {
        EffectMatcher p;
        ECBase::ECDynArray<CGameEffect *> found(0);
        EffectMatcherVector filters((EffectMatcher::Predicate)EffectMatcher::TypeIs, type, false);
        p.fn = (void *)&EffectMatcher::InvalidWordIs;
        p.arg = 0;
        p.flag = false;
        filters.push_back(p);
        if (excludedId != -1)
        {
            p.fn = (void *)&EffectMatcher::IdIs;
            p.arg = excludedId;
            p.flag = true;
            filters.push_back(p);
        }
        list->CollectEffectsMatchingPattern(&found, &filters);
        unsigned int i = 0;
        while (i < found.InlineSize())
        {
            CGameEffect *effect = found[i];
            initial = effect->engineParams.GetFloat(1) * initial;
            ++i;
        }
    }
    return initial;
}

// From src/Game/0x0079FA30_EffectsManager_RemoveAlpha.cpp
// FUNCTION: 0x0079FA30
int EffectsManager::RemoveAlpha(SEffectsHolder *holder, CGameEffect *effect)
{
    int excludedId = -1;
    if (effect != 0)
    {
        excludedId = effect->id;
    }
    float alpha = GetEffectFloatProduct(holder, EffectTypeAlpha, 1.0f, excludedId);
    holder->SetFadeScale(alpha);
    return 1;
}

#define DAO_MAX(a, b) ((a) < (b) ? (b) : (a))
#define DAO_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: 0x0079FA70
void EffectsManager::FitDurationToVisual(SEffectsHolder *holder, CGameEffect *effect, unsigned char flag)
{
    unsigned int id = effect->vfxHandle;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0 && obj->AsVisualEffect() != 0)
    {
        CCVisualEffect *vis = reinterpret_cast<CCVisualEffect *>(obj->AsVisualEffect());
        bool stop1 = vis->GetStopMode() == 1;
        int mode = effect->durationType;
        if (mode == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
        {
            if (stop1)
            {
                return;
            }
        }
        else if (mode != ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY && !stop1)
        {
            return;
        }
        if (!flag)
        {
            int dur = effect->duration;
            int total = DAO_MAX(obj->AnimationLength(0x1f6), 0);
            total += DAO_MAX(obj->AnimationLength(0x1f5), 0);
            int newDur;
            if (mode == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
            {
                int t3 = DAO_MAX(obj->AnimationLength(0x1f7), 0);
                if (stop1)
                {
                    newDur = DAO_MAX(DAO_MIN(dur, total) - t3, 0);
                }
                else
                {
                    newDur = DAO_MAX(dur - t3, 0);
                }
            }
            else
            {
                effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                newDur = total;
            }
            effect->duration = newDur;
        }
        else if (!stop1 && mode == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
        {
            holder->RemoveVfx(id, holder->immediate);
            SelectTopEffectVisual(holder, effect, false);
        }
    }
}

#undef DAO_MAX
#undef DAO_MIN

// From src/Game/0x0079FC10_EffectsManager_StartEffectVisual.cpp
// NONMATCHING: 17 bytes differ; esi/edi register swap between holder and effect when CGameObject::GetVisualParams (0x0079F540) is visible in the same TU
// FUNCTION: 0x0079FC10
void EffectsManager::StartEffectVisual(SEffectsHolder *holder, CGameEffect *effect, int flag)
{
    CGameEffect *e = effect;
    if (e->engineParams.GetInteger(2) > 0 && e->invalid == 0)
    {
        if (EffectsHolder::ShouldStartEffectVisual(e, holder))
        {
            ScopedEffectVisualParams lp;
            ((CGameObject *)holder)->GetVisualParams(e, &lp, (int *)&effect);
            int out = (int)effect;
            int h = e->vfxHandle;
            int handle = holder->CreateVisual((int)&lp, h, out, flag, 0);
            e->vfxHandle = handle;
            SelectTopEffectVisual(holder, e, true);
            return;
        }
    }
    e->engineParams.SetInteger(2, 0);
}

// From src/Game/0x0079FD00_SEffectsHolder_StartHeldVisualEffect.cpp
// FUNCTION: 0x0079FD00
void SEffectsHolder::StartHeldVisualEffect(int effectId)
{
    EffectsManager *manager = (EffectsManager *)EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (manager)
    {
        manager->ForEachMatchingEffect(this, &EffectMatcherVector(EffectMatcher::IdIs, effectId, false),
                                       &EffectsManager::StartHeldVisualCallback);
    }
}

// From src/Game/0x0079FD80_EffectsHolder_HasSimulateDeath.cpp
// FUNCTION: 0x0079FD80
bool EffectsHolder::HasSimulateDeath(bool param_1)
{
    EffectMatcher t;
    MatcherPattern matchers(t, (void *)&EffectMatcher::TypeIs, 0x415, false);
    if (param_1)
    {
        t.fn = (void *)&EffectMatcher::EngineFlagIs;
        t.arg = 4;
        t.flag = false;
        matchers.push_back(t);
    }
    t.fn = (void *)&EffectMatcher::InvalidWordIs;
    t.arg = 0;
    t.flag = false;
    matchers.push_back(t);
    EffectList *list = vf04();
    std::vector<void *> result(0);
    list->CollectEffectsMatchingPattern(&result, &matchers);
    bool empty = result.empty();
    return !empty;
}

// From src/Game/0x0079FE90_EffectsManager_RaiseApplyEffect.cpp
// FUNCTION: 0x0079FE90
void EffectsManager::RaiseApplyEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (holder->notify)
        {
            const int &abilityId = effect->abilityId;
            if (abilityId > 500000 && abilityId < 500100)
            {
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                if (holder->Get() == hero)
                {
                    EffectList *list = holder->GetEffectList();
                    if (list != 0)
                    {
                        EffectMatcherVector filter(
                            reinterpret_cast<EffectMatcher::Predicate>(&EffectMatcher::AbilityIsInjury), 0, false);
                        filter.push_back(EffectMatcher(&EffectMatcher::InvalidWordIs, 0, false));
                        std::vector<CGameEffect *> out(0);
                        list->CollectEffectsMatchingPattern(&out, &filter);
                        if (out.size() > 5)
                        {
                            ECBase::ECString s;
                            ECBase::ECString::Format(&s, L"%d", static_cast<int>(out.size()));
                            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43494e4a, &s, 0);
                        }
                    }
                }
            }
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_APPLY_EFFECT;
            ev->SetEffect(0, effect);
            holder->RunEventScript(reinterpret_cast<int>(ev));
        }
        StartEffectVisual(holder, effect, 0);
    }
}

// From src/Game/0x007A00A0_EffectsManager_ApplyVisualEffect.cpp
// FUNCTION: 0x007A00A0
int EffectsManager::ApplyVisualEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (effect->vfxHandle == -1)
        {
            if (effect->durationType == 5 && effect->effectType == EffectTypeVisual && holder->HasTopDeathEffect(false))
            {
                return 0;
            }
            if (EffectsHolder::ShouldStartEffectVisual(effect, holder) != 0)
            {
                int v = effect->GetInteger(0);
                effect->engineParams.SetInteger(2, v);
                int id = holder->CreateVisualForEffect(effect);
                effect->started = 0;
                effect->vfxHandle = id;
                unsigned int obj = holder->Get();
                effect->SetObject(0, (int)obj);
                SelectTopEffectVisual(holder, effect, true);
                return 0;
            }
            return 1;
        }
        return 3;
    }
    return 1;
}

// From src/Game/0x007A0150_EffectsManager_RemoveVisualEffect.cpp
// FUNCTION: 0x007A0150
int EffectsManager::RemoveVisualEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (effect->vfxHandle != -1)
        {
            holder->RemoveVfx(effect->vfxHandle, holder->immediate);
            effect->vfxHandle = -1;
            SelectTopEffectVisual(holder, effect, false);
        }
    }
    return 1;
}

// FUNCTION: 0x007A01A0
int EffectsManager::ApplyInteractiveMarker(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        effect->SetInteger(0, 0x47b);
        char on = g_ClientOptions->attr1D8.Get();
        if (on != 0)
        {
            return ApplyVisualEffect(holder, effect);
        }
        return 0;
    }
    return 1;
}

// From src/Game/0x007A0200_EffectsManager_RemoveInteractiveMarker.cpp
// FUNCTION: 0x007A0200
int EffectsManager::RemoveInteractiveMarker(SEffectsHolder *holder, CGameEffect *effect)
{
    return RemoveVisualEffect(holder, effect);
}

// FUNCTION: 0x007A0210
int EffectsManager::RemoveVisualEffectKeep(SEffectsHolder *holder, CGameEffect *effect)
{
    RemoveVisualEffect(holder, effect);
    return 3;
}

// From src/Game/0x007A0520_EffectsManager_RemoveAreaOfEffect.cpp
// FUNCTION: 0x007A0230
int EffectsManager::ApplyAreaOfEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    CCArea *area;
    unsigned int ownerId = holder->Get();
    CGameObject *owner = g_clientExoApp->GetGameObjectById(ownerId);
    int stationary = 1;
    Math::Vector4f position;
    Math::Vector4f orientation;
    if (effect != 0 && owner != 0)
    {
        area = reinterpret_cast<CCArea *>(owner->AsArea());
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        orientation.x = 0.0f;
        orientation.y = 0.0f;
        orientation.z = 0.0f;
        if (area != 0)
        {
            position.v = effect->GetVector(0)->v;
            orientation.v = effect->GetVector(1)->v;
        }
        else
        {
            CCObject *object = owner->AsObject();
            if (object != 0)
            {
                stationary = 0;
                area = object->GetArea();
                position.v = object->position.v;
                orientation.v = object->orientation.v;
            }
        }
        const unsigned instanceId = effect->aoeObjectId;
        if (instanceId != 0xffffffffu)
        {
            if (area != 0)
            {
                StartEffectVisual(holder, effect, reinterpret_cast<int>(&position));
                unsigned areaOfEffectId = effect->aoeObjectId;
                CCAreaOfEffectObject *found =
                    static_cast<CCAreaOfEffectObject *>(g_clientExoApp->GetAreaOfEffectObjectById(areaOfEffectId));
                if (found != 0 && found->attachedToId == -1)
                {
                    found->AttachToObject(ownerId);
                }
            }
            return 3;
        }
        if (area != 0)
        {
            StartEffectVisual(holder, effect, reinterpret_cast<int>(&position));
            CCAreaOfEffectObject *aoe = new CCAreaOfEffectObject(instanceId);
            aoe->SetCreatorId(effect->creatorId);
            int areaId = effect->GetInteger(0);
            aoe->stationary = stationary;
            aoe->SetAreaEffectId(areaId);
            int abilityId = effect->abilityId;
            aoe->abilityId = abilityId;
            {
                ECBase::ECString eventScript(*effect->GetString(0));
                if (!eventScript.empty())
                {
                    aoe->SetEventScript(effect->GetString(0));
                }
                aoe->AttachToObject(ownerId);
                int notify = holder->notify;
                int eventWasEnabled = aoe->IsEventEnabled(ScriptConst::EVENT_TYPE_ENTER);
                aoe->SetEventEnabled(ScriptConst::EVENT_TYPE_ENTER, notify);
                aoe->SetOrientation(&orientation.v);
                aoe->SetLocation(area, &position, 0);
                aoe->SetEventEnabled(ScriptConst::EVENT_TYPE_ENTER, eventWasEnabled);
                int effectId = effect->id;
                aoe->effectId = effectId;
                effect->SetObject(0, aoe->CGameObject_data.Get());
                effect->aoeObjectId = aoe->CGameObject_data.Get();
                unsigned creatorId = effect->creatorId;
                CGameObject *creator = g_clientExoApp->GetGameObjectById(creatorId);
                if (creator != 0 && creator->AsObject() == 0)
                {
                    aoe->SetCreatorId(0xffffffff);
                }
            }
            return 0;
        }
        return (holder->notify == 0) ? 3 : 1;
    }
    return 1;
}

// FUNCTION: 0x007A0520
int EffectsManager::RemoveAreaOfEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    unsigned int id = holder->Get();
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0 && effect != 0)
    {
        CGameObject *target = g_clientExoApp->GetGameObjectById(effect->aoeObjectId);
        if (target != 0)
        {
            CCAreaOfEffectObject *inner = (CCAreaOfEffectObject *)target->AsAreaOfEffectObject();
            if (inner != 0)
            {
                inner->effectId = -1;
                inner->ForScript_DestroyObject(0);
            }
        }
        effect->aoeObjectId = -1;
        effect->SetObject(0, -1);
        RemoveVisualEffect(holder, effect);
    }
    return 1;
}

// From src/Game/0x007A05B0_EffectsManager_ApplyParalyze.cpp
// FUNCTION: 0x007A05B0
int EffectsManager::ApplyParalyze(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    effect->flags = ScriptConst::EFFECT_FLAG_DISABLE_MOVEMENT | ScriptConst::EFFECT_FLAG_DISABLE_TURNING |
                    ScriptConst::EFFECT_FLAG_DISABLE_COMBAT | ScriptConst::EFFECT_FLAG_DISABLE_TALENTS |
                    ScriptConst::EFFECT_FLAG_DISABLE_SPELLS | ScriptConst::EFFECT_FLAG_DISABLE_SKILLS |
                    ScriptConst::EFFECT_FLAG_DISABLE_ITEMS | ScriptConst::EFFECT_FLAG_DISABLE_INPUT;
    effect->animationPriority = 0x3e6;
    StartEffectVisual(holder, effect, 0);
    holder->QueueEffectAnimation(effect);
    return 0;
}

// From src/Game/0x007A05F0_EffectsManager_RemoveParalyze.cpp
// FUNCTION: 0x007A05F0
int EffectsManager::RemoveParalyze(SEffectsHolder *holder, CGameEffect *effect)
{
    RemoveVisualEffect(holder, effect);
    return 1;
}

// From src/Game/0x007A0610_EffectsManager_ApplyMovementRate.cpp
// FUNCTION: 0x007A0610
int EffectsManager::ApplyMovementRate(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    float f = effect->engineParams.GetFloat(1);
    int id = effect->id;
    float g = GetEffectFloatProduct(holder, 9, f, id);
    id = effect->id;
    float h = GetEffectFloatProduct(holder, 0xb, g, id);
    holder->SetMovementSpeedMultiplier(h);
    return 0;
}

// From src/Game/0x007A0690_EffectsManager_RemoveMovementRate.cpp
// FUNCTION: 0x007A0690
int EffectsManager::RemoveMovementRate(SEffectsHolder *holder, CGameEffect *effect)
{
    int excludedId = -1;
    if (effect != 0)
    {
        excludedId = effect->id;
    }
    float f = GetEffectFloatProduct(holder, 9, 1.0f, excludedId);
    f = GetEffectFloatProduct(holder, 0xb, f, excludedId);
    holder->SetMovementSpeedMultiplier(f);
    return 1;
}

// FUNCTION: 0x007A06F0
int EffectsManager::ApplyAlpha(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    float f = effect->engineParams.GetFloat(1);
    int id = effect->id;
    float g = GetEffectFloatProduct(holder, EffectTypeAlpha, f, id);
    holder->SetFadeScale(g);
    return 0;
}

// From src/Game/0x007A0750_SEffectsHolder_StopAllEffectVisuals.cpp
// FUNCTION: 0x007A0750
void SEffectsHolder::StopAllEffectVisuals()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        VisualEffectMatchers filter;
        mgr->ForEachMatchingEffect(this, &filter.matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A07F0_SEffectsHolder_StopEffectVisualsMatching.cpp
// FUNCTION: 0x007A07F0
void SEffectsHolder::StopEffectVisualsMatching(EffectMatcherVector *filter)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    // VC8 merges the two compiler barriers while keeping this in ESI across
    // Get().
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr != 0)
    {
        EffectMatcherVector *matchers = filter;
        EffectMatcher matcher;
        matcher.fn = (void *)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers->push_back(matcher);
        mgr->ForEachMatchingEffect(this, matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A0840_EffectsManager_RaiseRemoveEffect.cpp
// FUNCTION: 0x007A0840
void EffectsManager::RaiseRemoveEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (holder->notify)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = ScriptConst::EVENT_TYPE_REMOVE_EFFECT;
            ev->SetEffect(0, effect);
            holder->RunEventScript((int)ev);
        }
        RemoveVisualEffect(holder, effect);
    }
}

// From src/Game/0x007A08E0_EffectsManager_RemoveEffect.cpp
// FUNCTION: 0x007A08E0
int EffectsManager::RemoveEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        int type = effect->effectType;
        if (effect->engineParams.GetFlag(3))
        {
            GameModeController *__restrict mode = g_clientExoApp->gameModeController;
            CameraControllerBase *camera = mode->cameraController;
            camera->SetObjectFollowed(holder->Get(), false);
        }
        if (unsigned(type) - 1 <= 10 && removeHandlers[type])
            return (this->*removeHandlers[type])(holder, effect);

        RaiseRemoveEffect(holder, effect);
        holder->SEffectsHolder_OnSyncEffectRemoved(effect);
        if (effect->effectType == 0x415 && !holder->HasTopDeathEffect(false) && !holder->HasSimulateDeath(false))
        {
            holder->SEffectsHolder_OnRevive();
        }
        if (type == 0x3f8)
        {
            EffectList *list = holder->GetEffectList();
            if (list)
            {
                ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
                float sum = 0.0f;
                CGameEffect **first = effects.RawFirst();
                unsigned count = first == 0 ? 0 : unsigned(effects.RawLast() - first);
                unsigned i = 0;
                _ReadWriteBarrier();
                if (i < count)
                {
                    do
                    {
                        unsigned available = first ? unsigned(effects.RawLast() - first) : 0;
                        CGameEffect *const &otherRef =
                            i < available ? first[i] : ECBase::ECDynArray<CGameEffect *>::s_default;
                        CGameEffect *other = otherRef;
                        if (other && other->effectType == 0x3f8 && other->id != effect->id)
                        {
                            sum = other->GetFloat(0) + sum;
                            first = effects.RawFirst();
                        }
                        ++i;
                    } while (i < count);
                }
                holder->SEffectsHolder_SetAbilityUpkeepCost(sum);
            }
        }
    }
    return 1;
}

// From src/Game/0x007A0A90_EffectsManager_EndEffect.cpp
// FUNCTION: 0x007A0A90
int EffectsManager::EndEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0 && effect->invalid == 0)
    {
        effect->SetInvalidWord(1);
        int r = RemoveEffect(holder, effect);
        if (r == 1)
        {
            holder->MarkEffectsDirty();
            if (holder->immediate != 0)
            {
                return 1;
            }
        }
        else
        {
            effect->SetInvalidWord(0);
        }
    }
    return 3;
}

// From src/Game/0x007A0AF0_EffectsManager_EndMatchingEffects.cpp
// FUNCTION: 0x007A0AF0
void EffectsManager::EndMatchingEffects(SEffectsHolder *holder, EffectMatcherVector *filter)
{
    ForEachMatchingEffect(holder, filter, &EffectsManager::EndEffect);
}

// From src/Game/0x007A0B10_EffectsManager_AgeEffect.cpp
// FUNCTION: 0x007A0B10
int EffectsManager::AgeEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 3;
    }
    if (effect->invalid == 1)
    {
        return 1;
    }
    if (!effect->started)
    {
        if (effect->engineParams.GetInteger(2) != 0)
        {
            if (IsVisualUnstarted(holder, effect))
            {
                goto skip;
            }
            unsigned char held = (unsigned char)IsHeldOrNonVisualEffect(effect);
            FitDurationToVisual(holder, effect, held);
        }
        effect->started = 1;
    }
skip:
    if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY && effect->started)
    {
        ObjectTimer *p = (ObjectTimer *)holder->GetObjectTimer();
        if (p != 0 && effect->started)
        {
            effect->AddElapsed(p->deltaMilliseconds);
        }
        if (effect->duration - effect->elapsed <= 0)
        {
            EndEffect(holder, effect);
        }
    }
    if (effect->effectType == EffectTypeInteractiveMarker)
    {
        int gameMode = g_clientExoApp->GetGameMode();
        bool b = g_ClientOptions->attr1D8.Get() != 0;
        if (!b || gameMode == ScriptConst::GM_CUTSCENE || gameMode == ScriptConst::GM_DIALOG)
        {
            RemoveVisualEffect(holder, effect);
        }
        else
        {
            ApplyVisualEffect(holder, effect);
        }
    }
    if (effect->invalid != 1)
    {
        if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT && effect->started)
        {
            return 1;
        }
        return 3;
    }
    return 1;
}

// From src/Game/0x007A0C20_EffectsManager_RemoveEffectAndDrop.cpp
// FUNCTION: 0x007A0C20
int EffectsManager::RemoveEffectAndDrop(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        EndEffect(holder, effect);
        holder->MarkEffectsDirty();
        return 1;
    }
    return 3;
}

// From src/Game/0x007A0C50_EffectsManager_RemoveEffectKeep.cpp
// FUNCTION: 0x007A0C50
int EffectsManager::RemoveEffectKeep(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (RemoveEffect(holder, effect) == 1)
        {
            holder->MarkEffectsDirty();
        }
    }
    return 3;
}

// From src/Game/0x007A0C90_EffectsHolder_RemoveMatchingEffects.cpp
// FUNCTION: 0x007A0C90
void EffectsHolder::RemoveMatchingEffects(EffectMatcherVector *matcherVector, bool includeProtected)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        if (!includeProtected)
        {
            matcherVector->push_back(EffectMatcher(EffectMatcher::DurationTypeIs, 6, true));
            matcherVector->push_back(EffectMatcher(EffectMatcher::DurationTypeIs, 5, true));
            matcherVector->push_back(EffectMatcher(EffectMatcher::DurationTypeIs, 4, true));
        }
        mgr->EndMatchingEffects((SEffectsHolder *)this, matcherVector);
    }
}

// From src/Game/0x007A0D30_SEffectsHolder_RemoveDeathEffects.cpp
// FUNCTION: 0x007A0D30
void SEffectsHolder::RemoveDeathEffects()
{
    DeathEffectMatchers matchers;
    RemoveMatchingEffects(&matchers.matchers, true);
}

// From src/Game/0x007A0DC0_EffectsHolder_RemoveSyncEffects.cpp
// FUNCTION: 0x007A0DC0
void EffectsHolder::RemoveSyncEffects()
{
    EffectMatcherVector filter(EffectMatcher::IsSync, 0, false);
    RemoveMatchingEffects(&filter, false);
}

// FUNCTION: 0x007A0E30
int EffectsManager::ApplyEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (!effect)
        return 1;
    if (effect->invalid)
        return 3;
    const unsigned upkeepType = 0x3f8;
    const unsigned simulateDeathType = 0x415;
    unsigned type = effect->effectType;
    if (type == ScriptConst::EFFECT_TYPE_INVALID)
    {
        effect->SetInvalidWord(1);
        return 3;
    }

    unsigned char follow = 0;
    g_rules->GetBool(0x88, type, 0xb996f185, &follow);
    if (follow)
    {
        GameModeController *__restrict mode = g_clientExoApp->gameModeController;
        CameraControllerBase *camera = mode->cameraController;
        camera->SetObjectFollowed(holder->Get(), true);
        effect->engineParams.SetFlag(3, 1);
    }
    if (type - 1 <= 10 && applyHandlers[type])
    {
        if (static_cast<unsigned char>(holder->IsActive()))
            return (this->*applyHandlers[type])(holder, effect);
        return 0;
    }

    if (effect->IsSync())
    {
        int ability = effect->abilityId;
        EffectList *list = holder->GetEffectList();
        CGameEffect *top;
        if (list && (top = list->GetDword_0x0()) && top->GetAnimationPriority() >= effect->GetAnimationPriority())
        {
            effect->SetInvalidWord(1);
            unsigned creatorId = effect->creatorId;
            _ReadWriteBarrier();
            CCObject *creator = g_clientExoApp->GetObjectById(creatorId);
            if (creator)
            {
                EffectMatcherVector filters(&EffectMatcher::AbilityIs, ability, false);
                filters.push_back(EffectMatcher(&EffectMatcher::CreatorIs, effect->creatorId, false));
                creator->RemoveMatchingEffects(&filters, false);
            }
        }

        C2DASource *table;
        float syncDistance;
        if (!effect->invalid && (table = g_rules->gdaStore->FindTable(0x65)) &&
            table->GetFloatByRowId(ability, 0x909085da, &syncDistance))
        {
            CClientExoApp *app = g_clientExoApp;
            CCObject *first = app->GetObjectById(holder->Get());
            app = g_clientExoApp;
            CCObject *second = app->GetObjectById(holder->SyncPartner(effect));
            if (first && second)
            {
                float actual = Math::Vector4f::Distance(first->position, second->position);
                if (actual > syncDistance + 1.0)
                {
                    effect->SetInvalidWord(1);
                    EffectMatcherVector filters(&EffectMatcher::AbilityIs, ability, false);
                    filters.push_back(EffectMatcher(&EffectMatcher::CreatorIs, effect->creatorId, false));
                    second->RemoveMatchingEffects(&filters, false);
                }
            }
        }
    }

    int invalid = effect->invalid;
    _ReadWriteBarrier();
    if (!invalid)
    {
        RaiseApplyEffect(holder, effect);
        if (type == upkeepType)
        {
            float initial = effect->GetFloat(0);
            EffectList *list = holder->GetEffectList();
            if (list)
            {
                ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
                float total = initial;
                unsigned count = effects.size();
                for (unsigned index = 0; index < count; ++index)
                {
                    CGameEffect *other = *static_cast<CGameEffect **>(effects.At(index));
                    if (count)
                        _ReadWriteBarrier();
                    else
                        _ReadWriteBarrier();
                    if (other && other->effectType == upkeepType)
                    {
                        int otherId = other->id;
                        _ReadWriteBarrier();
                        if (otherId != effect->id)
                            total += other->GetFloat(0);
                    }
                }
                holder->SEffectsHolder_SetAbilityUpkeepCost(total);
            }
        }
    }

    if (effect->GetAnimationPriority() > 0)
    {
        AnimBase *anim = holder->GetAnimation();
        if (anim)
        {
            unsigned id = effect->GetAnimation();
            if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
            {
                unsigned currentType = effect->effectType;
                _ReadWriteBarrier();
                if (!holder->HasEffectOfType(currentType))
                {
                    effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                    effect->duration = anim->GetNodeLengthById(id);
                }
                else
                {
                    effect->SetInvalidWord(1);
                }
            }
            else if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
            {
                int end = effect->duration;
                if (!anim->IsAnimationLooping(id))
                    end += anim->GetNodeLengthById(id);
                effect->duration = end;
            }
        }
    }
    if (effect->invalid)
        return 3;
    if (effect->effectType == simulateDeathType && !holder->HasTopDeathEffect(false) &&
        !holder->HasSimulateDeath(false))
        holder->SEffectsHolder_OnDeath();
    holder->QueueEffectAnimation(effect);
    if (EffectsHolder::TryStartEffectAnimation(holder, effect) && holder->notify)
        holder->SEffectsHolder_OnSyncEffectApplied(effect);
    return 0;
}

// From src/Game/0x007A12E0_EffectsManager_ApplyDeathEffectHandler.cpp
// FUNCTION: 0x007A12E0
int EffectsManager::ApplyDeathEffectHandler(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_DEATH;
    effect->animationPriority = 0x3e7;
    unsigned int row = effect->GetInteger(0);
    int iVar2 = effect->GetInteger(1);
    bool bl = (iVar2 == 0);
    int unsyncArg;
    *(bool *)&unsyncArg = bl;
    effect->animation = GdaTables::GetDeathAnimation(row, unsyncArg, 0);
    if (bl)
    {
        effect->engineParams.SetInteger(3, 1);
    }
    RaiseApplyEffect(holder, effect);
    if (effect->invalid != 0)
    {
        return 1;
    }
    EffectMatcherVector filter(EffectMatcher::DurationTypeIs, 5, false);
    EffectMatcher m;
    m.fn = (void *)&EffectMatcher::TypeIs;
    m.arg = EffectTypeVisual;
    m.flag = false;
    filter.push_back(m);
    m.fn = (void *)&EffectMatcher::InvalidWordIs;
    m.arg = 0;
    m.flag = false;
    filter.push_back(m);
    ForEachMatchingEffect(holder, &filter, &EffectsManager::RemoveEffectKeep);
    holder->QueueEffectAnimation(effect);
    return 0;
}

// From src/Game/0x007A1410_EffectsManager_RemoveDeathEffectHandler.cpp
// FUNCTION: 0x007A1410
int EffectsManager::RemoveDeathEffectHandler(SEffectsHolder *holder, CGameEffect *effect)
{
    RaiseRemoveEffect(holder, effect);
    EffectMatcher matcher;
    DeathRemoveMatchers matchers(matcher, &EffectMatcher::DurationTypeIs, 5, false);
    matcher.fn = (void *)&EffectMatcher::TypeIs;
    matcher.arg = EffectTypeVisual;
    matcher.flag = false;
    matchers.push_back(matcher);
    matcher.fn = (void *)&EffectMatcher::InvalidWordIs;
    matcher.arg = 0;
    matcher.flag = false;
    matchers.push_back(matcher);
    ForEachMatchingEffect(holder, &matchers, &EffectsManager::ApplyEffect);
    return 1;
}

// From src/Game/0x007A1500_EffectsManager_Update.cpp
// FUNCTION: 0x007A1500
void EffectsManager::Update(SEffectsHolder *holder)
{
    EffectMatcherVector matcher(0);
    ForEachMatchingEffect(holder, &matcher, &EffectsManager::AgeEffect);
}

// From src/Game/0x007A1570_EffectsManager_RemoveAllEffectsAndDrop.cpp
// FUNCTION: 0x007A1570
void EffectsManager::RemoveAllEffectsAndDrop(SEffectsHolder *holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, &EffectsManager::RemoveEffectAndDrop);
}

// From src/Game/0x007A15E0_EffectsManager_RemoveAllEffectsKeep.cpp
// FUNCTION: 0x007A15E0
void EffectsManager::RemoveAllEffectsKeep(SEffectsHolder *holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, &EffectsManager::RemoveEffectKeep);
}

// From src/Game/0x007A1650_EffectsManager_ApplyAllEffects.cpp
// FUNCTION: 0x007A1650
void EffectsManager::ApplyAllEffects(SEffectsHolder *holder)
{
    EffectMatcherVector first(0);
    {
        EffectMatcherVector second(0);
        ForEachMatchingEffect(holder, &second, &EffectsManager::ApplyEffect);
    }
    holder->MarkEffectsDirty();
}

// From src/Game/0x007A16F0_SEffectsHolder_RemoveAllEffectsAndDropQuiet.cpp
// FUNCTION: 0x007A16F0
void SEffectsHolder::RemoveAllEffectsAndDropQuiet()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        notify = 0;
        mgr->RemoveAllEffectsAndDrop(this);
        notify = 1;
    }
}

// From src/Game/0x007A1710_SEffectsHolder_RemoveAllEffects.cpp
// FUNCTION: 0x007A1710
void SEffectsHolder::RemoveAllEffects()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        immediate = 1;
        notify = 0;
        mgr->RemoveAllEffectsKeep(this);
        notify = 1;
        immediate = 0;
    }
}

// From src/Game/0x007A1740_SEffectsHolder_RemoveEffectById.cpp
// FUNCTION: 0x007A1740
void SEffectsHolder::RemoveEffectById(int effectId)
{
    IdMatchers matchers(effectId);
    RemoveMatchingEffects(&matchers, false);
}

// From src/Game/0x007A17D0_SEffectsHolder_ApplyAllEffects.cpp
// FUNCTION: 0x007A17D0
void SEffectsHolder::ApplyAllEffects(unsigned char param_1)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        notify = param_1;
        mgr->ApplyAllEffects(this);
        notify = 1;
    }
}

// From src/Game/0x007A1800_SEffectsHolder_UpdateEffects.cpp
// FUNCTION: 0x007A1800
void SEffectsHolder::UpdateEffects()
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr)
    {
        mgr->Update(this);
    }
}

// From src/Game/0x007A1820_EffectsManager_InitHandlerTables.cpp
// Slots 1 and 6 hold the folded stubs Stub::ReturnZero_8 (0x00A21F90) and
// Stub::ReturnTrue_8 (0x007421D0), reached through CSCommandHandler's folded
// handlers of the same bodies (two names for 0x007421D0: the original's two
// stores are both immediates).
// FUNCTION: 0x007A1820
void EffectsManager::InitHandlerTables()
{
    applyHandlers = (Handler *)::operator new(0x30);
    removeHandlers = (Handler *)::operator new(0x30);
    for (int i = 0; i < 12; ++i)
    {
        applyHandlers[i] = 0;
        removeHandlers[i] = 0;
    }
    applyHandlers[1] = reinterpret_cast<Handler>(&CSCommandHandler::AppearStart);
    removeHandlers[1] = reinterpret_cast<Handler>(&CSCommandHandler::FUN_007421D0);
    applyHandlers[EffectTypeInteractiveMarker] = &EffectsManager::ApplyInteractiveMarker;
    removeHandlers[EffectTypeInteractiveMarker] = &EffectsManager::RemoveInteractiveMarker;
    applyHandlers[EffectTypeVisual] = &EffectsManager::ApplyVisualEffect;
    removeHandlers[EffectTypeVisual] = &EffectsManager::RemoveVisualEffect;
    applyHandlers[EffectTypeAreaOfEffect] = &EffectsManager::ApplyAreaOfEffect;
    removeHandlers[EffectTypeAreaOfEffect] = &EffectsManager::RemoveAreaOfEffect;
    applyHandlers[EffectTypeCameraShake] = &EffectsManager::ApplyCameraShake;
    removeHandlers[EffectTypeCameraShake] = reinterpret_cast<Handler>(&CSCommandHandler::EquipItemStart);
    applyHandlers[EffectTypeDeath] = &EffectsManager::ApplyDeathEffectHandler;
    removeHandlers[EffectTypeDeath] = &EffectsManager::RemoveDeathEffectHandler;
    applyHandlers[EffectTypeParalyze] = &EffectsManager::ApplyParalyze;
    removeHandlers[EffectTypeParalyze] = &EffectsManager::RemoveParalyze;
    applyHandlers[9] = &EffectsManager::ApplyMovementRate;
    removeHandlers[9] = &EffectsManager::RemoveMovementRate;
    applyHandlers[11] = &EffectsManager::ApplyMovementRate;
    removeHandlers[11] = &EffectsManager::RemoveMovementRate;
    applyHandlers[EffectTypeAlpha] = &EffectsManager::ApplyAlpha;
    removeHandlers[EffectTypeAlpha] = &EffectsManager::RemoveAlpha;
}

// From src/Game/0x007A1920_EffectsManager_AddEffect.cpp
// FUNCTION: 0x007A1920
int EffectsManager::AddEffect(SEffectsHolder *holder, CGameEffect **effectRef)
{
    EffectList *list;
    int flag;
    if (*effectRef != 0)
    {
        flag = (*effectRef)->invalid;
        list = holder->GetEffectList();
        if (list != 0)
        {
            int type = (*effectRef)->durationType;
            if (type == ScriptConst::EFFECT_DURATION_TYPE_DEATH)
            {
                ECBase::ECDynArray<CGameEffect *> matches(0);
                list->CollectMatchingEffects(&matches, 0, 0, -1, 0, -1, ScriptConst::EFFECT_DURATION_TYPE_DEATH);
                if (matches.InlineSize() > 0)
                {
                    flag = 1;
                }
            }
            if (flag == 0)
            {
                if (ApplyEffect(holder, *effectRef) != 1)
                    goto add;
            }
            else if (flag != 1)
                goto add;
            (*effectRef)->SetInvalidWord(1);
        add:
            list->AddEffect(*effectRef);
            holder->MarkEffectsDirty();
        }
    }
    return 0;
}

// From src/Game/0x007A1A20_SEffectsHolder_AddEffect.cpp
// FUNCTION: 0x007A1A20
int SEffectsHolder::AddEffect(void *effect)
{
    EffectsManager *mgr = (EffectsManager *)EffectsManager::Get();
    if (mgr != 0)
    {
        return mgr->AddEffect(this, (CGameEffect **)&effect);
    }
    return 0;
}

bool EffectsManager::s_staticsInitialized;

// From src/Game/0x007A1A40_SEffectsHolder_ApplyDeathEffect.cpp
// FUNCTION: 0x007A1A40
void SEffectsHolder::ApplyDeathEffect()
{
    CGameEffect *e = new CGameEffect(7);
    unsigned int creator = this->Get();
    e->SetCreator(creator);
    e->durationType = 6;
    e->SetInteger(0, 1);
    AddEffect(e);
}

// The effects table's no-op slots share the exe's empty bodies (0x005BDCF0 no arguments, 0x00455850 one argument).
void SEffectsHolder::MarkEffectsDirty()
{
}

void SEffectsHolder::SetMovementSpeedMultiplier(float)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectApplied(CGameEffect *)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectRemoved(void *)
{
}

void SEffectsHolder::SEffectsHolder_OnDeath()
{
}

void SEffectsHolder::SEffectsHolder_OnRevive()
{
}

void SEffectsHolder::SEffectsHolder_SetAbilityUpkeepCost(float)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne_Arg1 (0x00401E40)
int SEffectsHolder::CreateVisualForEffect(void *)
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
unsigned char SEffectsHolder::IsActive()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SEffectsHolder::RemoveVfx(int, int)
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
AnimBase *SEffectsHolder::GetAnimation()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::ApplyCameraShake(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::QueueEffectAnimation(CGameEffect *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::SetFadeScale(float)
{
}

// FUNCTION: 0x007A1B00
int CCObject::AddMoveToLocationSubAction(void *object, void *position, unsigned char flag, float value, int a, int b)
{
    if (object != 0)
    {
        CDataArrays *p = new CDataArrays();
        p->SetFlag(1, *(int *)&flag);
        p->SetFloat(0, value);
        p->SetVector(0, (Math::Vector4f *)position);
        ((CCObject *)object)->AddSubAction(0xe, p, b, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A1BD0
int CCObject::AddApproachRangedSubAction(void *owner, unsigned int targetId, int flag1, float f0, float f1, int unused,
                                         int front)
{
    CCObject *self = static_cast<CGameObject *>(owner)->GetCreature();
    if (self != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetFlag(1, flag1);
        arr->SetFloat(0, f0);
        arr->SetFloat(1, f1);
        arr->SetObject(0, targetId);
        self->AddSubAction(0xf, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A1CC0
int CCObject::AddWaitSubAction(void *owner, int delayMs, int front)
{
    if (owner != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetInteger(0, delayMs);
        ((CCObject *)owner)->AddSubAction(0x24, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A1D70
int CCObject::AddSubAction41(CCObject *owner, unsigned int targetId, float distance, int value, int front)
{
    if (owner != 0)
    {
        CDataArrays *p = new CDataArrays();
        p->SetObject(0, targetId);
        p->SetFloat(0, distance);
        p->SetInteger(0, value);
        owner->AddSubAction(0x29, p, front, 0, 0);
        return 1;
    }
    return 0;
}
