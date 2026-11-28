#include <xmmintrin.h>
#include <StdWString.h>
#include <LocString.h>
#include <ResRef.h>

#include <intrin.h>
#include "Messages/IObservable.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
#include "CGameEffect.h"

#include "Stub.h"
class EffectList : public Stub
{
  public:
    EffectList();
    int data[5];
    void WriteToSave(void *);
    void ReadFromSave(void *, void *, void *);
    void CollectEffectsMatchingPattern(void *, void *);
};
namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() throw()
    {
        _Tidy();
    }
    int unk00;
    T *first;
    T *last;
    T *end;
};
} // namespace std
class EffectMatcher
{
  public:
    typedef bool(__stdcall *Fn)(CGameEffect *, int);
    static bool __stdcall IdIs(CGameEffect *, int);
    static bool __stdcall DurationTypeIs(CGameEffect *, int);
    static int TypeIs(void *, int);
    static void InvalidWordIs();
    void *fn;
    int arg;
    bool flag;
    EffectMatcher()
    {
    }
    EffectMatcher(void *f, int t, unsigned char b) : fn(f), arg(t), flag(b)
    {
    }
    EffectMatcher(int id) : fn((void *)&IdIs), arg(id), flag(false)
    {
    }
};
struct EffectMatcherDesc
{
    void *fn;
    int durationType;
    unsigned char flag;
};
class EffectMatcherVector : public std::vector<void *>
{
  public:
    EffectMatcherVector(unsigned int);
    EffectMatcherVector(EffectMatcher::Fn, int, bool);
    void PushBack(const EffectMatcher &);
    void PushBack(EffectMatcherDesc *);
};
class EffectsHolder
{
  public:
    virtual ~EffectsHolder();
    virtual EffectList *vf04();
    virtual EffectList *vf08();
    virtual unsigned int GetDefaultEffectFlags();
    void RemoveMatchingEffects(EffectMatcherVector *, bool);
    unsigned char notify;
    unsigned char immediate;
};
class SEffectsHolder : public EffectsHolder
{
  public:
    virtual void UpdateEffects();                            // new slot 4, matched, 0x007A1800
    virtual void ApplyAllEffects(unsigned char param_1);     // new slot 5, matched, 0x007A17D0
    virtual void RemoveAllEffects();                         // new slot 6, matched, 0x007A1710
    virtual void QueueEffectAnimation(CGameEffect *param_2); /* new slot 7, not yet matched, named after
                                                                CCObject::QueueEffectAnimation */
    virtual unsigned int GetOwnerId() = 0;
    virtual unsigned char CallAttributeVfunction15() = 0;
    virtual void RunEventScript(int event_id) = 0;
    virtual void *GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int animId); /* new slot 12, not yet matched, named
                                                        after CCObject::PlayAnimation */
    virtual void MarkEffectsDirty();                 /* new slot 13, not yet matched, named after
                                                        CCCreature::MarkEffectsDirty */
    virtual /*?*/ void SetControllerInteractionCount(
        /* signature not read: see the disassembly */); /* new slot 14, not yet
                                                           matched, named after
                                                           CCCreature::SetControllerInteractionCount
                                                         */
    virtual void *CreateVisualForEffect(void *effect);  /* new slot 15, not yet matched, named
                                                           after CCArea::CreateVisualForEffect */
    virtual int CreateVisual(int a0, int a1, int a2, int a3,
                             int a4);                      // new slot 16, matched, 0x00689AA0
    virtual void RemoveVfx(int handle, int immediate);     /* new slot 17, not yet matched, named
                                                              after CCObject::RemoveVfx */
    virtual void ApplyCameraShake(void *effect);           /* new slot 18, not yet matched, named after
                                                              CCObject::ApplyCameraShake */
    virtual void SetAnimationPaused(unsigned char paused); /* new slot 19, not yet matched, named after
                                                              CCObject::SetAnimationPaused */
    virtual void ApplyDeathEffect();                       // new slot 20, matched, 0x007A1A40
    virtual void RemoveDeathEffects();                     // new slot 21, matched, 0x007A0D30
    virtual void SetMovementSpeedMultiplier(float value);  /* new slot 22, not yet matched, named after
                                                              CCCreature::SetMovementSpeedMultiplier */
    virtual void SetFadeScale(float value);                /* new slot 23, not yet matched, named
                                                              after CCObject::SetFadeScale */
    virtual int GetAnimation();                            /* new slot 24, not yet matched, named after
                                                              CCObject::GetAnimation */
    virtual int GetModelLodLevel();                        /* new slot 25, not yet matched, named after
                                                              CCObject::GetModelLodLevel */
    virtual unsigned char IsNotDeathblowing();             /* new slot 26, not yet matched, named after
                                                              CCObject::IsNotDeathblowing */
    virtual int IsActive(); /* new slot 27, not yet matched, named after CCObject::IsActive */
    virtual void SEffectsHolder_OnSyncEffectApplied(
        CGameEffect *effect);                                      /* new slot 28, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_OnSyncEffectApplied */
    virtual void SEffectsHolder_OnSyncEffectRemoved(void *effect); /* new slot 29, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_OnSyncEffectRemoved */
    virtual void SEffectsHolder_OnDeath();                         /* new slot 30, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_OnDeath */
    virtual void SEffectsHolder_OnRevive();                        /* new slot 31, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_OnRevive */
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value); /* new slot 32, not yet matched, named after
                                                                      CCCreature::SEffectsHolder_SetAbilityUpkeepCost */
    virtual void ReadFromSave(void *a, void *b,
                              void *c); // new slot 33, matched, 0x0079F220
    virtual ~SEffectsHolder();

    void WriteToSave(void *saveStruct);
    SEffectsHolder();
    bool HasTopDeathEffect(bool requireFlag3);
    bool HasEffectOfType(int type);
    void StartHeldVisualEffect(int effectId);
    void StopAllEffectVisuals();
    void StopEffectVisualsMatching(EffectMatcherVector *filter);
    void RemoveAllEffectsAndDropQuiet();
    void RemoveEffectById(int effectId);
    int AddEffect(void *effect);
};

namespace SmartData
{
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
} // namespace SmartData

namespace SmartData
{
template <class T, class A, class B, class C> class Attribute
{
  public:
    Attribute(const T &value) throw();
    virtual ~Attribute();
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
    virtual void vf54(unsigned int v);
    int Get();
    int pad[3];
};
} // namespace SmartData

class CGameObject
{
  public:
    virtual ~CGameObject();                                                 // slot 0, 0x00689B00
    virtual void SetId(int unique);                                         /* new slot 1, not yet matched, named after
                                                                               CCObject::SetId */
    virtual int vf08();                                                     /* new slot 2, not yet matched */
    virtual int vf0C();                                                     /* new slot 3, not yet matched */
    virtual int vf10();                                                     /* new slot 4, not yet matched */
    virtual int vf14();                                                     /* new slot 5, not yet matched */
    virtual int vf18();                                                     /* new slot 6, not yet matched */
    virtual int vf1C();                                                     /* new slot 7, not yet matched */
    virtual int vf20();                                                     /* new slot 8, not yet matched */
    virtual int vf24();                                                     /* new slot 9, not yet matched */
    virtual int vf28();                                                     /* new slot 10, not yet matched */
    virtual int vf2C();                                                     /* new slot 11, not yet matched */
    virtual int vf30();                                                     /* new slot 12, not yet matched */
    virtual void *GetItemContainer();                                       /* new slot 13, not yet matched, named after
                                                                               CCObject::GetItemContainer */
    virtual void vf38();                                                    /* new slot 14, not yet matched */
    virtual void *AsEffectsHolder();                                        /* new slot 15, not yet matched, named after
                                                                               CCArea::AsEffectsHolder */
    virtual void vf40();                                                    /* new slot 16, not yet matched */
    virtual void vf44();                                                    /* new slot 17, not yet matched */
    virtual void vf48();                                                    /* new slot 18, not yet matched */
    virtual void vf4C();                                                    /* new slot 19, not yet matched */
    virtual void vf50();                                                    /* new slot 20, not yet matched */
    virtual void SaveToStruct(void *saveBlock);                             // new slot 21, matched, 0x00A582C0
    virtual unsigned char LoadPlacementFromStruct(void *gff4Struct, int b); /* new slot 22, not yet matched, named after
                                                                               CCObject::LoadPlacementFromStruct */
    virtual int ReadFields(void *a1, void *a2,
                           void *a3);             // new slot 23, matched, 0x006042C0
    virtual void GetDebugString(void *outString); // new slot 24, matched, 0x00A57F70
    virtual void vf64();                          /* new slot 25, not yet matched */
    virtual void vf68();                          /* new slot 26, not yet matched */
    virtual void vf6C();                          /* new slot 27, not yet matched */
    virtual void vf70();                          /* new slot 28, not yet matched */
    bool IsOfTypeMask(unsigned int mask);
    CGameObject(unsigned char objectType, unsigned int objectId);
    static void DefineObjectIdField(void *saveTemplate);
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        CGameObject_data;
    union {
        unsigned char objectType;
        unsigned char typeId;
    };
};

namespace ECBase
{
class ECString;
template <class K> class ECHashParams
{
};
template <class K, class V, class P> class ECHashMap
{
};
} // namespace ECBase
class TlkString;
namespace Messages
{
class MessageReceiver
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer
{
  public:
    virtual void OnNotify(void *);
    virtual void OnNotifierDestroyed(void *);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    virtual void OnNotify(void *);
    virtual ~MessageObserver();
};

class Observable : public IObservable
{
  public:
    virtual ~Observable();
    virtual void AddObserver(void *);
    virtual void RemoveObserver(void *);
    virtual void NotifyObservers(void *);
    int unk4[13];
};
} // namespace Messages
namespace SmartData
{
class NamedMemberLookup;
class ExternalStorage;
class IAttribute
{
  public:
    virtual void *FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification> : public IAttribute,
                                                         public Messages::Observable
{
  public:
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    SmartObject();
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~SmartObject();
};
template <> class Attribute<ECBase::ECString, NoMemberLookup, ExternalStorage, ObserverNotification>
{
  public:
    Attribute(const ECBase::ECString &) throw();
    ~Attribute();
    int unk0[3];
    ECBase::ECString *storage;
};
template <> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const LocString &);
    ~Attribute();
    int unk0[13];
};
} // namespace SmartData
namespace std
{
template <class T> class set
{
  public:
    struct Node
    {
        Node *left;
        Node *parent;
        Node *right;
        int value;
        char color, nil;
    };
    int unk0;
    Node *head;
    int size;
    Node *_Buynode();
    set()
    {
        head = _Buynode();
        head->nil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~set();
};
} // namespace std
namespace Core
{
template <class T> class ListQueue
{
  public:
    int unk0[4];
    ListQueue(unsigned int);
    ~ListQueue();
};
} // namespace Core
class ScriptVariableTable
{
  public:
    ScriptVariableTable();
    ~ScriptVariableTable();
    int unk0[53];
};
class CurrentActionQueue
{
  public:
    CurrentActionQueue();
    int unk0[7];
};
class ObjectTimer
{
  public:
    ObjectTimer();
    int unk0[3];
};
class AnimBase;
class CRoom;
class Command;
class CScriptEvent;
struct SetWrap
{
    std::set<void *> s;
};
namespace Math
{
struct __declspec(align(16)) Vector4f
{
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
    Vector4f(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    __forceinline Vector4f &operator=(const Vector4f &other)
    {
        *(__m128 *)this = *(__m128 *)&other;
        return *this;
    }
    __forceinline void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
} // namespace Math
class AnimationRequest;
struct Quaternion
{
    float x, y, z, w;
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f)
    {
    }
};
class CCObject;
class CGameObjectArray
{
  public:
    unsigned int AddObject(unsigned int, CCObject *);
};
class CClientExoApp
{
  public:
    int unk0[0xcc / 4];
    CGameObjectArray *objectArray;
};
extern CClientExoApp *g_clientExoApp;
extern int g_invalidTeamId;
extern unsigned int DAT_00B5940C;
unsigned int Crc32Wide(void *, int);
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    CCObject(unsigned char type, unsigned int id);
    virtual void SaveToStruct(void *);
    virtual unsigned char LoadPlacementFromStruct(void *, int);
    virtual int ReadFields(void *, void *, void *);
    virtual void GetDebugString(void *);
    virtual void QueueEffectAnimation(CGameEffect *);
    virtual unsigned int GetOwnerId();
    virtual unsigned char CallAttributeVfunction15();
    virtual void RunEventScript(int);
    virtual void *GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual void *CreateVisualForEffect(void *);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void RemoveVfx(int, int);
    virtual void ApplyCameraShake(void *);
    virtual void SetAnimationPaused(unsigned char);
    virtual void SetFadeScale(float);
    virtual int GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual int IsActive();
    virtual ~CCObject();

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                         SmartData::ObserverNotification>
        tagAttribute;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        worldPositionX;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        worldPositionY;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        worldOrientationY;
    ECBase::ECString tagText;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        nameAttribute;
    std::vector<unsigned int> attachedIds;
    unsigned int attachedToId;
    char pad_11C[4];
    Math::Vector4f position;
    Math::Vector4f orientation;
    Quaternion placementRotation;
    int roomId;
    AnimBase *animBase;
    EffectList *effectList;
    Core::ListQueue<unsigned int> *projectileQueue;
    int unk160;
    int field164;
    std::vector<AnimationRequest *> animationRequestsOnce;
    std::vector<AnimationRequest *> animationRequestsLooping;
    int field188;
    unsigned char visibilityState;
    unsigned char visibilityTarget;
    char pad_18E[2];
    float fadeValue;
    float appliedFadeValue;
    float fadeScale;
    float appliedFadeScale;
    int unk1A0;
    unsigned char fadeFlag;
    unsigned char appliedFadeFlag;
    char pad_1A6[2];
    int unk1A8;
    unsigned char visible;
    char pad_1AD[3];
    Math::Vector4f groundVector;
    float groundHeight;
    unsigned char groundCacheValid;
    char pad_1C5[3];
    int visibilityLock;
    ECBase::ECString wsA;
    ECBase::ECString wsB;
    ECBase::ECString wsC;
    ECBase::ECString wsD;
    unsigned char shownInRoom;
    unsigned char notHeldByCutscene;
    unsigned char sceneControlled;
    char pad_23F[1];
    int lodClass;
    float unk244;
    int unk248;
    float unk24C;
    unsigned char unk250;
    char pad_251[3];
    unsigned int areaId;
    unsigned char animBaseCreated;
    unsigned char isPlotDestination;
    unsigned char isPlotGiver;
    char pad_25B[1];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        mapNoteVisibleAttribute;
    ECBase::ECString eventScriptName;
    unsigned char eventScriptSet;
    char pad_289[3];
    SetWrap disabledEvents;
    std::vector<void *> eventListeners;
    CScriptEvent *currentScriptEvent;
    CScriptEvent *redirectedEvent;
    int aiLevel;
    int aiLevelLock;
    ObjectTimer *objectTimer;
    unsigned char destroyable;
    unsigned char destroyRequested;
    char pad_2BE[2];
    int immortal;
    unsigned char plot;
    unsigned char active;
    unsigned char alwaysVisible;
    char pad_2C7[1];
    Command *previousCommand;
    Core::ListQueue<Command *> commandQueue;
    CurrentActionQueue *currentActionQueue;
    ScriptVariableTable scriptVariables;
    int lastHostileActor;
    int reactionOverrideSet;
    int reactionOverrideValue;
    int groupId;
    int teamId;
    int originalTeamId;
    float interactionRadius;
    int field3D0;
    int commandResult;
    ResRef resRef;
    char pad_419[3];
    CRoom *room;
    unsigned char manualPlacement;
    unsigned char deactivationPending;
    char pad_422[2];
    unsigned int savedUnavailableLodLevels;
    int savedModelLodLevel;
    unsigned char unk42C;
    unsigned char unk42D;
    unsigned char unk42E;
    unsigned char mouseOver;
    unsigned char dragSelectHighlight;
    unsigned char registeredInWorld;
    char pad_432[0xE];
};

// A member registered under its name: the name hashed, the member added, its
// name recorded. Called with a literal, so the name is a temporary bound to the
// reference (the original has no /GS buffer cookie for it).
static __forceinline void AddNamedMember(SmartData::IAttribute *self, const ECBase::ECString &name, void *member)
{
    unsigned int key = Crc32Wide((void *)name.c_str(), name.size());
    self->AddMember(key, member);
    self->SetMemberName((void *)&name, key);
}

// FUNCTION: 0x00699670
CCObject::CCObject(unsigned char type, unsigned int id)
    : CGameObject(type, id), SmartData::SmartObject(), SEffectsHolder(), tagAttribute(ECBase::ECString()),
      worldPositionX(0.0f), worldPositionY(0.0f), worldOrientationY(0.0f), nameAttribute(LocString()), attachedIds(0),
      attachedToId(-1), roomId(-1), animBase(0), effectList(0), animationRequestsOnce(0), animationRequestsLooping(0),
      appliedFadeValue(0.0f), fadeScale(1.0f), appliedFadeScale(0.0f), fadeFlag(0), appliedFadeFlag(0), visible(0),
      visibilityLock(0), shownInRoom(0), notHeldByCutscene(1), unk248(0), unk24C(0.0f), unk250(0), areaId(DAT_00B5940C),
      animBaseCreated(0), isPlotDestination(0), isPlotGiver(0), mapNoteVisibleAttribute(false), eventListeners(0),
      previousCommand(0), commandQueue(0), interactionRadius(0.0f)
{
    fadeValue = 0.0f;
    room = 0;
    savedUnavailableLodLevels = 0;
    savedModelLodLevel = -1;
    unk42C = 1;
    unk42D = 0;
    unk42E = 0;
    mouseOver = 0;
    dragSelectHighlight = 0;
    registeredInWorld = 0;
    position.Set(0.0f, 0.0f, 0.0f);
    orientation.Set(0.0f, 1.0f, 0.0f);
    effectList = new EffectList;
    projectileQueue = 0;
    visibilityState = 0;
    visibilityTarget = 0;
    unk1A0 = 0;
    groundVector = Math::Vector4f(0.0f, 0.0f, 1.0f);
    groundHeight = 0.0f;
    groundCacheValid = 0;
    field188 = 0;
    objectTimer = new ObjectTimer;
    unk160 = 0;
    field164 = 0;
    sceneControlled = 0;
    lodClass = 2;
    unk244 = 1.0f;
    deactivationPending = 0;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.vf54(objects->AddObject(CGameObject_data.Get(), this));
    destroyable = 1;
    destroyRequested = 0;
    aiLevel = -1;
    aiLevelLock = 0;
    lastHostileActor = -1;
    plot = 0;
    currentScriptEvent = 0;
    redirectedEvent = 0;
    reactionOverrideSet = 0;
    reactionOverrideValue = 0;
    groupId = -1;
    teamId = g_invalidTeamId;
    originalTeamId = g_invalidTeamId;
    immortal = 0;
    currentActionQueue = new CurrentActionQueue;
    commandResult = 0x80000000;
    active = 1;
    alwaysVisible = 0;
    field3D0 = 0;
    mapNoteVisibleAttribute.vf54(false);
    eventScriptSet = 0;
    AddNamedMember((SmartData::IAttribute *)this, L"ID", &CGameObject_data);
    tagAttribute.storage = &tagText;
    AddNamedMember((SmartData::IAttribute *)this, L"Tag", &tagAttribute);
    AddNamedMember((SmartData::IAttribute *)this, L"Name", &nameAttribute);
    AddNamedMember((SmartData::IAttribute *)this, L"WorldPositionX", &worldPositionX);
    AddNamedMember((SmartData::IAttribute *)this, L"WorldPositionY", &worldPositionY);
    AddNamedMember((SmartData::IAttribute *)this, L"WorldOrientationY", &worldOrientationY);
    AddNamedMember((SmartData::IAttribute *)this, L"MapNoteVisible", &mapNoteVisibleAttribute);
    manualPlacement = 0;
}
