struct B0  { virtual ~B0(); char pad[0x14]; };
namespace SmartData { struct SmartObject { virtual void GetClassInfo(); virtual void Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~SmartObject(); char pad[4]; }; }
typedef SmartData::SmartObject B18;
namespace Messages { struct MessageObserver { virtual void OnNotify(); virtual void OnNotifierDestroyed(); virtual ~MessageObserver(); char pad[0x10]; }; }
typedef Messages::MessageObserver B20;
namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> struct ECHashMap {}; }
namespace SmartData { struct IAttribute; struct NamedMemberLookup; struct InternalStorage; struct ObserverNotification; template<class T, class N, class S, class O> struct Attribute { virtual void FindMember(); }; }
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> B34;
struct B38 { virtual ~B38(); char pad[0x34]; };
struct B70 { virtual ~B70(); char pad[0x3CC]; };

struct CCObject : B0, B18, B20, B34, B38, B70 {
    CCObject(int a, int b);
    virtual ~CCObject();
    void CreateAnimBase(int a);
};

struct Vec4 { float x, y, z, w; Vec4() : x(0.0f), y(0.0f), z(0.0f) {} };
struct AttackRecordList { char pad[12]; AttackRecordList(); ~AttackRecordList(); };
namespace std { template<class T> struct vector { char pad[16]; vector(unsigned n); ~vector(); }; }

struct CProjectile : CCObject {
    CProjectile();
    virtual ~CProjectile();


    bool launched;
    bool stuckInTarget;
    char padA[2];
    int life;
    int state;
    char padB[4];
    Vec4 velocity;
    float mass;
    float initialSpeed;
    float distanceFlown;
    float modelLength;
    float modelWidth;
    float arrivedSeconds;
    float ceasingSeconds;
    float cessationLength;
    int attachedVfxHandle;
    void* flyingSound;
    AttackRecordList records;
    std::vector<unsigned int> reportedObjects;
    int projectileRow;
    int targetHook;
    int attachedVfxRow;
    int ammoBaseItem;
    int casterHook;
    bool fromAbility;
    bool wideAngle;
    bool usesAmmunition;
    unsigned int casterId;
    unsigned int targetId;
    unsigned int eventTargetId;
    char padC[8];
    Vec4 sourcePosition;
    Vec4 destination;
    float holdOffset;
    void* impactEvent;
    std::vector<void*> onHitEvents;
};

// FUNCTION: 0x007E8410
CProjectile::CProjectile() : CCObject(9, -1), reportedObjects(0), onHitEvents(0)
{
    holdOffset = 0.0f;
    modelLength = 0.0f;
    modelWidth = 0.0f;
    mass = 0.0f;
    launched = false;
    initialSpeed = 0.0f;
    stuckInTarget = false;
    distanceFlown = 0.0f;
    projectileRow = 0;
    arrivedSeconds = 0.0f;
    targetHook = 0;
    ceasingSeconds = 0.0f;
    attachedVfxRow = 0;
    cessationLength = 0.0f;
    ammoBaseItem = 0;
    casterHook = 2;
    fromAbility = false;
    wideAngle = false;
    usesAmmunition = false;
    impactEvent = 0;
    life = 0;
    state = 0;
    flyingSound = 0;
    casterId = 0xffffffff;
    targetId = 0xffffffff;
    eventTargetId = 0xffffffff;
    attachedVfxHandle = -1;
    CreateAnimBase(1);
}

