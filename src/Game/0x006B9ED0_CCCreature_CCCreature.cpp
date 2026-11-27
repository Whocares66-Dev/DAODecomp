// Reconstructs the creature interfaces, attributes, containers, and controller
// state.
class CCCreature;
class CCCreatureStats;
class CCreatureAttribute;
class ClassRank;
class PortraitProperties;
class EffectGUIInfo;
class Equipment;
class Inventory;
class PartyTactics;
namespace std {
class wstring {
  int pad[7];

public:
  wstring();
  ~wstring();
};
template <class T> class vector {
  char pad[16];

public:
  vector(unsigned int);
  void _Tidy() throw();
  ~vector() { ((vector<void *> *)this)->_Tidy(); }
};
template <class T> class set {
  int pad[3];

public:
  set(unsigned int);
  ~set();
};
} // namespace std
class LocString {
  char pad[8];

public:
  std::wstring text;
  LocString();
  LocString(unsigned int);
  short unk24;
};
class TlkString : public LocString {
public:
  TlkString() {}
  TlkString(unsigned int x) : LocString(x) {}
};
namespace ECBase {
struct ECString : public std::wstring {};
template <class T> class ECDynArray : public std::vector<T> {
public:
  ECDynArray(unsigned int n);
};
} // namespace ECBase
namespace SmartData {
class NoMemberLookup {};
class PointerMemberLookup {};
class IndexedPointerMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L = NoMemberLookup, class S = InternalStorage,
          class N = ObserverNotification>
class Attribute {
  char pad[16];

public:
  Attribute(const T &) throw();
  ~Attribute();
};
template <class T, class L, class S, class N>
class Attribute<ECBase::ECDynArray<T>, L, S, N> {
  int pad[7];

public:
  Attribute(const ECBase::ECDynArray<T> &);
  ~Attribute();
};
template <class T, class L, class S, class N>
class Attribute<ECBase::ECDynArray<T *>, L, S, N> {
  int pad[7];

public:
  Attribute(const std::vector<T *> &);
  ~Attribute();
};
template <class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
  char pad[40];

public:
  Attribute(const std::wstring &);
  ~Attribute();
};
template <class L, class S, class N> class Attribute<TlkString, L, S, N> {
  char pad[52];

public:
  Attribute(const LocString &);
  ~Attribute();
};
} // namespace SmartData
template <> inline std::vector<SmartData::Attribute<short> >::~vector() {
  ((std::vector<SmartData::Attribute<unsigned int> > *)this)->_Tidy();
}

// The full shared headers contain conflicting stand-ins (including a namespace
// named CCCreature); these declarations preserve their verified subobject
// layouts.
class CGameObject {
public:
  virtual ~CGameObject();
  int pad4[5];
};
namespace Messages {
class MessageReceiver {
public:
  virtual void *GetClassInfo();
  virtual ~MessageReceiver();
  int unk4;
};
class Observer {
public:
  virtual void OnNotify(void *);
  virtual ~Observer();
  int observed[4];
};
class Observable {
public:
  virtual ~Observable();
  virtual void AddObserver(void *);
  virtual void RemoveObserver(void *);
  virtual void NotifyObservers(void *);
  int unk4;
};
class MessageObserver : public MessageReceiver, public Observer {
public:
  virtual void OnNotify(void *);
  virtual ~MessageObserver();
};
} // namespace Messages
namespace ECBase {
template <class K> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap {};
} // namespace ECBase
namespace SmartData {
class IAttribute {
public:
  virtual void *FindMember(unsigned);
  virtual ~IAttribute();
};
class NamedMemberLookup {};

template <class K, class V, class P, class L, class S, class N>
class Attribute<ECBase::ECHashMap<K, V, P>, L, S, N>
    : public IAttribute, public Messages::Observable {
public:
  virtual void *FindMember(unsigned);
  int padC[12];
};
class SmartObject
    : public Messages::MessageObserver,
      public Attribute<ECBase::ECHashMap<unsigned, IAttribute *,
                                         ECBase::ECHashParams<unsigned> >,
                       NamedMemberLookup, InternalStorage,
                       ObserverNotification> {
public:
  virtual void *GetClassInfo();
  virtual ~SmartObject();
};
} // namespace SmartData
class EffectsHolder {
public:
  virtual ~EffectsHolder();
};
class SEffectsHolder : public EffectsHolder {
public:
  int pad4[0x3cc / 4];
};
class CCObject : public CGameObject,
                 public SmartData::SmartObject,
                 public SEffectsHolder {
public:
  CCObject(int, int);
  virtual ~CCObject();
};
#include "ItemPossessor.h"

class SyncAlign {
  char pad[16];

public:
  SyncAlign(CCCreature *);
  ~SyncAlign();
};
class SoundEmitter {
  char pad[0x60];

public:
  SoundEmitter();
  ~SoundEmitter();
};
class MovementController {
  char pad[0x100];

public:
  MovementController();
  ~MovementController();
};
class MeleeRings {
  char pad[16];

public:
  MeleeRings();
  ~MeleeRings();
};
class AttackRecordList {
  char pad[12];

public:
  AttackRecordList();
  ~AttackRecordList();
};
class CreaturePool;
struct CreaturePoolRef {
  CreaturePool *value;
  CreaturePoolRef() : value(0) {}
  ~CreaturePoolRef();
};
class LookAt;
class PortraitRenderer;
namespace Physics {
class PhysicsControllerCapsule;
}
class Resource;
class Resources {
public:
  Resources();
  Resources(const Resources &);
  ~Resources();
  Resource *resource;
};
namespace Math {
struct Vector4f {
  float x, y, z, w;
  Vector4f() : x(0.0), y(0.0), z(0.0) {}
};
} // namespace Math
extern unsigned char DAT_00B593FC;
class CCCreature : public CCObject, public ItemPossessor {
public:
  class LockedQueue {
    char pad[0x44];

  public:
    LockedQueue(unsigned);
    ~LockedQueue();
  };
  class SoundSetData {
    int pad[18];

  public:
    SoundSetData(Resources);
    ~SoundSetData();
  };
  CCCreature(int, int, int);
  virtual ~CCCreature();
  void InitMembers();
  virtual void *FindItemByTag(void *);
  virtual ItemMove TakeItemsByTag(void *, int);
  virtual int CountItemsByTag(void *);
  virtual int unk14();
  virtual ItemLocation *GetItemLocation();
  virtual void OnItemAdded(void *);
  virtual void OnItemRemoved(void *);
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      isCreature;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      tag;
  SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      description;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      rank;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      portrait;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      isHostile;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      isInParty;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      isDeadAttribute;
  SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      combatTarget;
  SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attributes;
  SmartData::Attribute<
      ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
      SmartData::InternalStorage, SmartData::ObserverNotification>
      classRanks;
  SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      heroicStats;
  SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      heroicPartyStats;
  SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      portraitProperties;
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      floatyType;
  SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      effectList;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      paralyzed;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      poisoned;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      canChangeEquipment;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      isSummonedCreature;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      summonedCreatureId;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      inCombatAttribute;
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      equipmentLayout;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      canSwitchWeaponSets;
  SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      currentAction;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      currentActionIcon;
  SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      pendingAction;
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      pendingActionIcon;
  SmartData::Attribute<
      ECBase::ECDynArray<SmartData::Attribute<
          short, SmartData::NoMemberLookup, SmartData::InternalStorage,
          SmartData::ObserverNotification> >,
      SmartData::IndexedMemberLookup, SmartData::InternalStorage,
      SmartData::ObserverNotification>
      minimizedSkillHeaders;
  SmartData::Attribute<
      ECBase::ECDynArray<SmartData::Attribute<
          short, SmartData::NoMemberLookup, SmartData::InternalStorage,
          SmartData::ObserverNotification> >,
      SmartData::IndexedMemberLookup, SmartData::InternalStorage,
      SmartData::ObserverNotification>
      minimizedTalentHeaders;
  SyncAlign syncAlign;
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      abilityUpkeepCost;
  char pad764[0x4];
  LookAt *lookAt;
  bool lookAtEnabled;
  char pad76D[0x3];
  Physics::PhysicsControllerCapsule *physicsController;
  bool snappingToGround;
  char pad775[0x3];
  int controllerInteractionCount;
  float controllerRadius;
  float controllerHeight;
  float controllerCenterY;
  float unk788;
  PortraitRenderer *portraitRenderer;
  int bodyBagId;
  bool corpseDecayStarted;
  char pad795[0xB];
  Math::Vector4f unk7A0;
  char pad7B0[0x4];
  bool modelBuildAllowed;
  char pad7B5[0xF];
  SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      stats;
  char pad7D4[0x24];
  bool handItemStealthDirty;
  bool controllable;
  char pad7FA[0x2];
  std::vector<void *> field_0x7FC;
  LockedQueue lockedQueue;
  std::vector<void *> field_0x850;
  char pad860[0x10];
  SoundEmitter soundEmitter;
  SoundEmitter soundEmitter2;
  char pad930[0x10];
  int unk940;
  int unk944;
  char pad948[0xC];
  float unk954;
  char unk958;
  char pad959[0xB];
  int unk964;
  bool unk968;
  bool unk969;
  char pad96A[0x2];
  std::wstring soundSetName;
  std::wstring unk988;
  SoundSetData soundSetData;
  int unk9EC;
  Math::Vector4f vel9F0;
  char padA00[0x8];
  int selectionVfxHandle;
  int selectionVfxRow;
  bool cursorTargeted;
  char padA11[0x3];
  int pooledVfxHandle;
  char padA18[0x8];
  Math::Vector4f areaSlotPosition;
  MovementController movementController;
  float bodyTiltA;
  float bodyTiltB;
  float unkB38;
  float unkB3C;
  bool placementDirty;
  bool applyAtOnce;
  char padB42[0x2];
  MeleeRings meleeRings;
  AttackRecordList attackRecords;
  CreaturePoolRef creaturePoolRef;
  char padB64[0x4];
  int lightSubsetIndex;
  char padB6C[0x4];
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      userSelected;
  char padB80[0x4];
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      canLevelUp;
  int trackable;
  std::vector<unsigned int> ownedAreasOfEffect;
  std::vector<unsigned int> triggerSet;
  char padBB8[0x8];
  std::vector<void *> unkBC0;
  char padBD0[0x10];
  SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      equipment;
  SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      inventory;
  SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      tactics;
  char padC10[0x8];
  std::set<int> perceivedIds;
  int unkC24;
  std::vector<unsigned int> pendingHostilityChanged;
  // Layout stand-in for the members initialized together before EH state 0x55.
  struct unkC38 {
    int stealthCheckCountdown;
    bool stealthCheckDue;
    char padC3D[3];
    std::vector<unsigned int> unkC40;
    char padC50[0x14];
    int statsFloaty;
    int interactionFloaty;
    int offscreenIndicatorFloaty;
    int itemConditionResult;

    __forceinline unkC38()
        : stealthCheckCountdown(0), stealthCheckDue(false), unkC40(0),
          statsFloaty(0), interactionFloaty(0), offscreenIndicatorFloaty(0),
          itemConditionResult(0) {}
  } unkC38;
  int field_C74;
  int field_C78;
  int field_C7C;
  bool field_C80;
  char padC81[0x3];
  float ambientAccumulatorMs;
  int decayTime;
  bool decayDelaySet;
  char padC8D[0x3];
  int ghost;
  bool isStatue;
  bool inPartyFlag;
  char padC96[0x2];
  float heartbeatPeriod;
  float heartbeatTimer;
  std::vector<std::wstring> temporaryAnimationTrees;
  int equippableSlotMask;
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      showAsAllyOnMap;
  bool equippedItemsScaled;
  char padCC5[0xB];
  Math::Vector4f roamCenter;
  float roamDistance;
  bool roamReturnPending;
  char padCE5[0x3];
  int roamCheckTimer;
  char padCEC[0x8];
  int field_0xCF4;
  int importance;
  bool modelOnScreen;
  char padCFD[0x3];
  float timeSinceFullUpdate;
  char padD04[0xC];
  Math::Vector4f mapIconPosition;
};
// FUNCTION: 0x006B9ED0
CCCreature::CCCreature(int objectId, int a, int b)
    : CCObject(DAT_00B593FC, objectId), isCreature(true), tag(std::wstring()),
      description(TlkString(0)), rank(0), portrait(std::wstring()),
      isHostile(false), isInParty(false), isDeadAttribute(false),
      combatTarget(0), attributes(std::vector<CCreatureAttribute *>(0)),
      classRanks(std::vector<ClassRank *>(0)),
      heroicStats(std::vector<CCreatureAttribute *>(0)),
      heroicPartyStats(std::vector<CCreatureAttribute *>(0)),
      portraitProperties(0), floatyType(0),
      effectList(std::vector<EffectGUIInfo *>(0)), paralyzed(false),
      poisoned(false), canChangeEquipment(true), isSummonedCreature(false),
      summonedCreatureId(~0u), inCombatAttribute(false), equipmentLayout(0),
      canSwitchWeaponSets(true), currentAction(LocString()),
      currentActionIcon(std::wstring()), pendingAction(LocString()),
      pendingActionIcon(std::wstring()),
      minimizedSkillHeaders(
          ECBase::ECDynArray<SmartData::Attribute<
              short, SmartData::NoMemberLookup, SmartData::InternalStorage,
              SmartData::ObserverNotification> >(0)),
      minimizedTalentHeaders(
          ECBase::ECDynArray<SmartData::Attribute<
              short, SmartData::NoMemberLookup, SmartData::InternalStorage,
              SmartData::ObserverNotification> >(0)),
      syncAlign(this), abilityUpkeepCost(0.0f), lookAt(0), lookAtEnabled(true),
      physicsController(0), snappingToGround(false),
      controllerInteractionCount(1), controllerRadius(-1.0f),
      controllerHeight(-1.0f), controllerCenterY(0.0f), unk788(0.0f),
      portraitRenderer(0), bodyBagId(-1), corpseDecayStarted(false),
      modelBuildAllowed(true), stats(0), handItemStealthDirty(false),
      controllable(true), field_0x7FC(0), lockedQueue(32), field_0x850(0),
      unk940(0), unk944(0), unk954(0.0f), unk958(3), unk964(0), unk968(true),
      unk969(false), soundSetData(Resources()), selectionVfxHandle(-1),
      selectionVfxRow(0), cursorTargeted(false), pooledVfxHandle(-1),
      bodyTiltA(0.0f), bodyTiltB(0.0f), unkB38(0.0f), unkB3C(0.0f),
      placementDirty(false), applyAtOnce(false), lightSubsetIndex(-1),
      userSelected(false), canLevelUp(false), trackable(1),
      ownedAreasOfEffect(0), triggerSet(0), unkBC0(0), equipment(0),
      inventory(0), tactics(0), perceivedIds(0), pendingHostilityChanged(0),
      unkC38(), field_C74(0), field_C78(0), field_C7C(0), field_C80(false),
      ambientAccumulatorMs(0.0f), decayTime(0), decayDelaySet(false), ghost(0),
      isStatue(false), inPartyFlag(false), heartbeatPeriod(0.0f),
      heartbeatTimer(0.0f), temporaryAnimationTrees(0), equippableSlotMask(-1),
      showAsAllyOnMap(false), equippedItemsScaled(false), roamDistance(0.0f),
      roamReturnPending(false), roamCheckTimer(0), field_0xCF4(0),
      importance(0), modelOnScreen(false), timeSinceFullUpdate(0.0f) {
  InitMembers();
}
