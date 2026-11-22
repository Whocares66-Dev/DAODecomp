// Candidate for 0x00752110 CCPlaceable::CCPlaceable(const CCPlaceable&). Check: python tools/daocheck.py <this file>

#include "Resources.h"  // verified class header (tools/adopt.py)
#include "ResRef.h"  // verified class header (tools/adopt.py)
namespace std {

template<class K> class vector {
public:
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

struct TlkString {};
class ItemRepository;
class PlaceableStateTable;
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };
struct NamedMemberLookup {};
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); };
template<class T> struct IndexedPointerMemberLookup {};

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<class L, class S, class N> class Attribute<TlkString,L,S,N> { public: Attribute(const Attribute&); ~Attribute(); int pad[13]; };
}

namespace Messages {
class MessageReceiver { public: virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void* message); virtual ~Observer(); int pad[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void* message); virtual ~MessageObserver(); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); };
}
class CGameObject { public: virtual ~CGameObject(); int pad[5]; };
class SEffectsHolder { public: virtual ~SEffectsHolder(); int pad; };
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(const CCObject& source);
    virtual ~CCObject();
    char pad0[0x440 - 0x78];
};



template<class T> class FixedArray {
public:
    FixedArray(const FixedArray& other);
    ~FixedArray();
    int pad[2];
};

struct LocString {
    unsigned char resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class ItemPossessor { public: ItemPossessor() {} virtual ~ItemPossessor() {} };


class CCPlaceable : public CCObject, public ItemPossessor {
public:
    CCPlaceable(const CCPlaceable& source);
    virtual ~CCPlaceable();

    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isPlaceable;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> placeableName;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryAction;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondaryAction;
    unsigned short appearance;
    ResRef artMode;
    ResRef field533;
    std::wstring keyName;
    LocString locString590;
    LocString locPopupText;
    int pickLock;
    int keyRequired;
    int autoRemoveKey;
    int trapDetected;
    int field5F0;
    int field5F4;
    int trapDisarmable;
    int groundPile;
    int isBodyBag;
    int field604;
    int field608;
    int field60C;
    unsigned char usesOwnRoom;
    int dieWhenEmpty;
    int cannotAddItems;
    unsigned char field61C;
    int isStatic;
    int noObjectId;
    int trapFlag;
    int trapDetectable;
    int trapOneShot;
    int field634;
    unsigned char baseType;
    float turnRate;
    unsigned char field640;
    int trapDetection;
    int trapDisarm;
    unsigned char trapType;
    int field650;
    PlaceableStateTable* stateTable;
    unsigned short state;
    float roomDarkness;
    unsigned int trapCreator;
    unsigned int lootableObjectId;
    unsigned short bodyBagAppearanceType;
    int health;
    int maxHealth;
    float occlusionFactor;
    SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup<ItemRepository*>, SmartData::InternalStorage, SmartData::ObserverNotification> inventory;
    int field688;
    unsigned short action;
    FixedArray<unsigned int> walkPatches;
    std::vector<unsigned int> positionList;
    int roomId1;
    int roomId2;
    int doorMoving;
    int field6B4;
    Resources field6B8;
    int treasureRank;
    int treasureCategory;
    int interactionMarker;
    float height;
    unsigned char stateAnimationPlaying;
    unsigned char collisionEventRaised;
    int spawnHandled;
    unsigned char loadFinished;
    int collisionMask;
    float targetFacing;
    unsigned char turning;
    int roomSeenState;
};

// FUNCTION: 0x00752110
CCPlaceable::CCPlaceable(const CCPlaceable& source)
    : CCObject(source), ItemPossessor(),
    isPlaceable(source.isPlaceable),
    placeableName(source.placeableName),
    primaryAction(source.primaryAction),
    secondaryAction(source.secondaryAction),
    appearance(source.appearance),
    artMode(source.artMode),
    field533(source.field533),
    keyName(source.keyName),
    locString590(source.locString590),
    locPopupText(source.locPopupText),
    pickLock(source.pickLock),
    keyRequired(source.keyRequired),
    autoRemoveKey(source.autoRemoveKey),
    trapDetected(source.trapDetected),
    field5F0(source.field5F0),
    field5F4(source.field5F4),
    trapDisarmable(source.trapDisarmable),
    groundPile(source.groundPile),
    isBodyBag(source.isBodyBag),
    field604(source.field604),
    field608(source.field608),
    field60C(source.field60C),
    usesOwnRoom(source.usesOwnRoom),
    dieWhenEmpty(source.dieWhenEmpty),
    cannotAddItems(source.cannotAddItems),
    field61C(source.field61C),
    isStatic(source.isStatic),
    noObjectId(source.noObjectId),
    trapFlag(source.trapFlag),
    trapDetectable(source.trapDetectable),
    trapOneShot(source.trapOneShot),
    field634(source.field634),
    baseType(source.baseType),
    turnRate(source.turnRate),
    field640(source.field640),
    trapDetection(source.trapDetection),
    trapDisarm(source.trapDisarm),
    trapType(source.trapType),
    field650(source.field650),
    stateTable(source.stateTable),
    state(source.state),
    roomDarkness(source.roomDarkness),
    trapCreator(source.trapCreator),
    lootableObjectId(source.lootableObjectId),
    bodyBagAppearanceType(source.bodyBagAppearanceType),
    health(source.health),
    maxHealth(source.maxHealth),
    occlusionFactor(source.occlusionFactor),
    inventory(source.inventory),
    field688(source.field688),
    action(source.action),
    walkPatches(source.walkPatches),
    positionList(source.positionList),
    roomId1(source.roomId1),
    roomId2(source.roomId2),
    doorMoving(source.doorMoving),
    field6B4(source.field6B4),
    field6B8(source.field6B8),
    treasureRank(source.treasureRank),
    treasureCategory(source.treasureCategory),
    interactionMarker(source.interactionMarker),
    height(source.height),
    stateAnimationPlaying(source.stateAnimationPlaying),
    collisionEventRaised(source.collisionEventRaised),
    spawnHandled(source.spawnHandled),
    loadFinished(source.loadFinished),
    collisionMask(source.collisionMask),
    targetFacing(source.targetFacing),
    turning(source.turning),
    roomSeenState(source.roomSeenState)
{}


