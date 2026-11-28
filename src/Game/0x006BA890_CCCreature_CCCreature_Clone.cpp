// Reconstructed default initialization used by the clone constructor.
#include "ItemPossessor.h"
// MeleeRings.h pulls in the real <vector>/<string>, which this file's stand-in
// std::wstring cannot share (left to convert,
// dev/2026-11-24-class-Movement.md): only the member's size and its two special
// members are used. The std::list/vector views MeleeRing.h used to carry (this
// file is built on them; left to convert).
#include <string.h>
#include <xutility>
namespace std
{
template <class T> struct list
{
    int pad[4];
    list(int);
    ~list() throw();
    void push_back(const T &);
    void _Tidy() throw();
    template <class U> void ListRemoveValue(U *);
};
template <class T> class vector
{
  public:
    vector(unsigned int);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    void push_back(const T &);
    void push_back(T &);
    int allocator;
    T *first, *last, *end;
    unsigned size() const;
    __forceinline unsigned _Size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (i >= _Size())
            _invalid_parameter_noinfo();
        return first[i];
    }
    void resize(unsigned);
    void resize(unsigned, T);
    void clear()
    {
        T *l = last;
        if (first > l)
            _invalid_parameter_noinfo();
        T *f = first;
        if (f > last)
            _invalid_parameter_noinfo();
        if (f != l)
        {
            int n = last - l;
            T *p = f + n;
            if (n > 0)
                memmove_s(f, n * sizeof(T), l, n * sizeof(T));
            last = p;
        }
    }
};
} // namespace std
class MeleeRings
{
  public:
    int pad[4];
    MeleeRings();
    ~MeleeRings();
};
#undef RegisterClass
extern unsigned char DAT_00B593FC;
class CCCreature;
class CCCreatureStats;
class PortraitProperties;
class CCreatureAttribute;
class ClassRank;
class EffectGUIInfo;
class Equipment;
class Inventory;
class PartyTactics;
class CreaturePool;
namespace std
{
struct wstring
{
    char pad[28];
    wstring();
    ~wstring();
};

template <class T> struct set
{
    int pad[3];
    set(unsigned);
    ~set();
};
} // namespace std
namespace Messages
{
class MessageReceiver
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void RegisterClass();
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
    int pad[4];
};
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    virtual ~MessageObserver();
    virtual void OnNotify(void *);
};
class Observable
{
  public:
    virtual ~Observable();
    virtual void AddObserver(void *);
    virtual void RemoveObserver(void *);
    virtual void NotifyObservers(void *);
    int unk4;
};
} // namespace Messages
namespace ECBase
{
struct ECString : std::wstring
{
};
template <class T> struct ECHashParams
{
};
template <class K, class V, class P> struct ECHashMap
{
};
} // namespace ECBase
namespace SmartData
{
struct NoMemberLookup
{
};
struct PointerMemberLookup
{
};
struct IndexedPointerMemberLookup
{
};
struct IndexedMemberLookup
{
};
struct NamedMemberLookup
{
};
struct InternalStorage
{
};
struct ObserverNotification
{
};
class IAttribute
{
  public:
    virtual void *FindMember(unsigned);
    virtual ~IAttribute();
};
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute
{
  public:
    Attribute(const T &) throw();
    ~Attribute();
    int pad[4];
};
template <class K, class V, class P>
class Attribute<ECBase::ECHashMap<K, V, P>, NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable
{
  public:
    virtual void *FindMember(unsigned);
    int pad[12];
};
class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned, IAttribute *, ECBase::ECHashParams<unsigned> >, NamedMemberLookup>
{
  public:
    virtual ~SmartObject();
};
} // namespace SmartData
class CGameObject
{
  public:
    virtual ~CGameObject();
    int pad[5];
};
class EffectsHolder
{
  public:
    virtual ~EffectsHolder();
    unsigned char notify, immediate;
};
class SEffectsHolder : public EffectsHolder
{
  public:
    virtual ~SEffectsHolder();
};
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    CCObject(int, int);
    virtual ~CCObject();
    int pad[(0x440 - 0x78) / 4];
};
struct LocString
{
    int unk0, unk4;
    std::wstring text;
    int unk24;
    LocString();
};
struct TlkString : LocString
{
};
namespace ECBase
{
}
namespace SmartData
{
template <> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const std::wstring &);
    ~Attribute();
    int pad[10];
};
template <> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const LocString &);
    ~Attribute();
    int pad[13];
};
template <class T, class L> class Attribute<ECBase::ECDynArray<T>, L, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const std::vector<T> &);
    ~Attribute();
    int pad[7];
};
} // namespace SmartData
namespace SmartData
{
template <>
class Attribute<ECBase::ECDynArray<Attribute<short> >, IndexedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const ECBase::ECDynArray<Attribute<short> > &);
    ~Attribute();
    int pad[7];
};
} // namespace SmartData
namespace std
{
template <> struct vector<SmartData::Attribute<unsigned> >
{
    int pad[4];
    void _Tidy() throw();
};
} // namespace std
namespace ECBase
{
template <> class ECDynArray<SmartData::Attribute<short> >
{
  public:
    ECDynArray(unsigned);
    ~ECDynArray()
    {
        ((std::vector<SmartData::Attribute<unsigned> > *)this)->_Tidy();
    }
    int pad[4];
};
} // namespace ECBase
class SyncAlign
{
  public:
    SyncAlign(CCCreature *);
    ~SyncAlign();
    int pad[4];
};
class SoundEmitter
{
  public:
    SoundEmitter();
    ~SoundEmitter();
    int pad[24];
};
class MovementController
{
  public:
    MovementController();
    ~MovementController();
    int pad[64];
};

class AttackRecordList
{
  public:
    AttackRecordList();
    ~AttackRecordList();
    int pad[3];
};
// This constructor initializes three components; MeleeRing's vector helper
// leaves them uninitialized.
struct CloneVector4f
{
    float x, y, z, w;
    CloneVector4f() : x(0.0), y(0.0), z(0.0)
    {
    }
};
struct Stub
{
    Stub();
    Stub(const Stub &);
    int value;
};
struct CreaturePoolRef
{
    CreaturePool *value;
    CreaturePoolRef() : value(0)
    {
    }
    ~CreaturePoolRef();
};
class CCCreature : public CCObject, public ItemPossessor
{
  public:
    virtual ~CCCreature();
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void *FindItemByTag(void *);
    virtual ItemMove TakeItemsByTag(void *, int);
    virtual int CountItemsByTag(void *);
    virtual int unk14();
    virtual ItemLocation *GetItemLocation();
    virtual void OnItemAdded(void *);
    virtual void OnItemRemoved(void *);
    class LockedQueue
    {
      public:
        LockedQueue(unsigned);
        ~LockedQueue();
        int pad[17];
    };
    class SoundSetData
    {
      public:
        SoundSetData(Stub);
        ~SoundSetData();
        int pad[18];
    };
    SmartData::Attribute<bool> isCreature;
    SmartData::Attribute<ECBase::ECString> tag;
    SmartData::Attribute<TlkString> description;
    SmartData::Attribute<int> rank;
    SmartData::Attribute<ECBase::ECString> portrait;
    SmartData::Attribute<bool> isHostile, isInParty, isDeadAttribute;
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> combatTarget;
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup> attributes;
    SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup> classRanks;
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup> heroicStats,
        heroicPartyStats;
    SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> portraitProperties;
    SmartData::Attribute<int> floatyType;
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup> effectList;
    SmartData::Attribute<bool> paralyzed, poisoned, canChangeEquipment, isSummonedCreature;
    SmartData::Attribute<unsigned> summonedCreatureId;
    SmartData::Attribute<bool> inCombatAttribute;
    SmartData::Attribute<unsigned> equipmentLayout;
    SmartData::Attribute<bool> canSwitchWeaponSets;
    SmartData::Attribute<TlkString> currentAction;
    SmartData::Attribute<ECBase::ECString> currentActionIcon;
    SmartData::Attribute<TlkString> pendingAction;
    SmartData::Attribute<ECBase::ECString> pendingActionIcon;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >, SmartData::IndexedMemberLookup>
        minimizedSkillHeaders, minimizedTalentHeaders;
    SyncAlign syncAlign;
    SmartData::Attribute<float> abilityUpkeepCost;
    int pad764[(0x790 - 0x764) / 4];
    unsigned bodyBagId;
    int pad794[3];
    CloneVector4f unk7A0;
    int pad7B0[5];
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> stats;
    int pad7D4[10];
    std::vector<void *> unk7FC;
    LockedQueue lockedQueue;
    std::vector<void *> unk850;
    int pad860[4];
    SoundEmitter soundEmitter, soundEmitter2;
    int pad930[15];
    std::wstring soundSetName, unk988;
    SoundSetData soundSetData;
    int unk9EC;
    CloneVector4f vel9F0;
    int padA00[8];
    CloneVector4f areaSlotPosition;
    MovementController movementController;
    float bodyTiltA, bodyTiltB, unkB38, unkB3C;
    unsigned char placementDirty, applyAtOnce;
    short padB42;
    MeleeRings meleeRings;
    AttackRecordList attackRecords;
    CreaturePoolRef creaturePoolRef;
    int padB64[3];
    SmartData::Attribute<bool> userSelected;
    int unkB80;
    SmartData::Attribute<bool> canLevelUp;
    int unkB94;
    std::vector<unsigned> ownedAreasOfEffect, triggerSet;
    int padBB8[2];
    std::vector<void *> unkBC0;
    int padBD0[4];
    SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> equipment;
    SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> inventory;
    SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> tactics;
    int padC10[2];
    std::set<int> perceivedIds;
    int unkC24;
    std::vector<unsigned> pendingHostilityChanged;
    int padC38[2];
    std::vector<unsigned> unkC40;
    int padC50[9];
    int field_C74, field_C78, field_C7C;
    bool field_C80;
    char padC81[31];
    std::vector<std::wstring> temporaryAnimationTrees;
    int unkCB0;
    SmartData::Attribute<bool> showAsAllyOnMap;
    int padCC4[3];
    CloneVector4f roamCenter;
    int padCE0[12];
    CloneVector4f mapIconPosition;
    CCCreature(void *);
};
// FUNCTION: 0x006BA890
CCCreature::CCCreature(void *)
    : CCObject(DAT_00B593FC, -1), isCreature(false), tag(std::wstring()), description(LocString()), rank(0),
      portrait(std::wstring()), isHostile(false), isInParty(false), isDeadAttribute(false), combatTarget(0),
      attributes(std::vector<CCreatureAttribute *>(0)), classRanks(std::vector<ClassRank *>(0)),
      heroicStats(std::vector<CCreatureAttribute *>(0)), heroicPartyStats(std::vector<CCreatureAttribute *>(0)),
      portraitProperties(0), floatyType(0), effectList(std::vector<EffectGUIInfo *>(0)), paralyzed(false),
      poisoned(false), canChangeEquipment(false), isSummonedCreature(false), summonedCreatureId(0),
      inCombatAttribute(false), equipmentLayout(0), canSwitchWeaponSets(false), currentAction(LocString()),
      currentActionIcon(std::wstring()), pendingAction(LocString()), pendingActionIcon(std::wstring()),
      minimizedSkillHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)),
      minimizedTalentHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)), syncAlign(this),
      abilityUpkeepCost(0.0f), bodyBagId(-1), stats(0), unk7FC(0), lockedQueue(32), unk850(0), soundSetData(Stub()),
      bodyTiltA(0.0), bodyTiltB(0.0), unkB38(0.0), unkB3C(0.0), placementDirty(false), applyAtOnce(false),
      userSelected(false), canLevelUp(false), ownedAreasOfEffect(0), triggerSet(0), unkBC0(0), equipment(0),
      inventory(0), tactics(0), perceivedIds(0), pendingHostilityChanged(0), unkC40(0), field_C74(0), field_C78(0),
      field_C7C(0), field_C80(false), temporaryAnimationTrees(0), showAsAllyOnMap(false)
{
}
