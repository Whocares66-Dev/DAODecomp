
// best attempt, score 4 (0 = match), matched before an upstream rename: only
// names need updating
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
#include <string>
template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);
template <> std::basic_string<wchar_t>::~basic_string();

namespace std
{
template <class T> class vector
{
  public:
    int pad[4];
    vector(const vector &other);
    ~vector();
};
struct unk_20byte_fwd;
} // namespace std
struct unk_20byte;
namespace std
{
template <> class vector<unk_20byte>
{
  public:
    int pad[4];
    vector(const vector &other);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};

template <class K> class set
{
  public:
    int pad[3];
    set(const set &other);
    ~set();
};
} // namespace std

class TlkString;
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad[4];
    ECDynArray(const ECDynArray &other);
    ~ECDynArray();
};
class ECString;
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase

namespace SmartData
{
class NoMemberLookup
{
};
class NamedMemberLookup
{
};
class InternalStorage
{
};
class ExternalStorage
{
};
class ObserverNotification
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    int pad[4];
    Attribute(const Attribute &other) throw();
    ~Attribute();
};

template <> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    int pad[13];
    Attribute(const Attribute &other);
    ~Attribute();
};
} // namespace SmartData

namespace Messages
{
class MessageReceiver
{
  public:
    virtual void GetClassInfo();
    virtual void *Clone() = 0;
    virtual void *RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};
class Observer
{
  public:
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    virtual void OnNotify(void *message);
    virtual ~MessageObserver();
};
} // namespace Messages

namespace Messages
{
class Observable
{
  public:
    virtual ~Observable();
    int pad[13];
};
} // namespace Messages
namespace SmartData
{
class IAttribute
{
  public:
    virtual void *FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification> : public IAttribute,
                                                         public Messages::Observable
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual ~Attribute();
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    SmartObject(const SmartObject &other);
    virtual void GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~SmartObject();
};
} // namespace SmartData

class EffectsHolder
{
  public:
    virtual ~EffectsHolder();
};

class SEffectsHolder : public EffectsHolder
{
  public:
    SEffectsHolder(const SEffectsHolder &o) : EffectsHolder(o), notify(o.notify), immediate(o.immediate)
    {
    }
    unsigned char notify;
    unsigned char immediate;
    char pad[2];
};

class CGameObject
{
  public:
    CGameObject(const CGameObject &o) : field_0x4(o.field_0x4), type(o.type)
    {
    }
    virtual ~CGameObject();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        field_0x4;
    unsigned char type;
    char pad[3];
};

struct SetWrap
{
    std::set<unsigned int> s;
    SetWrap(const SetWrap &o) : s(o.s)
    {
    }
};

class Elem16
{
  public:
    int pad[4];
    Elem16(const Elem16 &other);
    ~Elem16();
};

struct unk_20byte
{
    int pad[5];
};

class ScriptVars
{
  public:
    std::vector<unk_20byte> elems[13];
    int field_0xd0;
};

struct Blob41
{
    unsigned char b[0x41];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    CCObject(const CCObject &other);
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
    std::wstring tagText;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        nameAttribute;
    ECBase::ECDynArray<unsigned int> attachedIds;
    unsigned int attachedToId;
    char pad_11C[4];
    float position_x;
    float position_y;
    float position_z;
    char pad_12C[4];
    float orientation_x;
    float orientation_y;
    float orientation_z;
    char pad_13C[4];
    float rot_x;
    float rot_y;
    float rot_z;
    float rot_w;
    int roomId;
    void *animBase;
    void *effectList;
    void *projectileQueue;
    int unk160;
    int field164;
    std::vector<unsigned int> animationRequestsOnce;
    std::vector<unsigned int> animationRequestsLooping;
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
    float gv_x;
    float gv_y;
    float gv_z;
    char pad_1BC[4];
    float groundHeight;
    unsigned char groundCacheValid;
    char pad_1C5[3];
    int visibilityLock;
    std::wstring wsA;
    std::wstring wsB;
    std::wstring wsC;
    std::wstring wsD;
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
    std::wstring eventScriptName;
    unsigned char eventScriptSet;
    char pad_289[3];
    SetWrap disabledEvents;
    std::vector<unsigned int> eventListeners;
    void *currentScriptEvent;
    void *redirectedEvent;
    int aiLevel;
    int aiLevelLock;
    void *objectTimer;
    unsigned char destroyable;
    unsigned char destroyRequested;
    char pad_2BE[2];
    int immortal;
    unsigned char plot;
    unsigned char active;
    unsigned char alwaysVisible;
    char pad_2C7[1];
    void *previousCommand;
    Elem16 commandQueue;
    void *currentActionQueue;
    ScriptVars scriptVariables;
    int lastHostileActor;
    int reactionOverrideSet;
    int reactionOverrideValue;
    int groupId;
    int teamId;
    int originalTeamId;
    float interactionRadius;
    int field3D0;
    int commandResult;
    Blob41 blob;
    char pad_419[3];
    void *room;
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

// FUNCTION: 0x007515D0
CCObject::CCObject(const CCObject &o)
    : CGameObject(o), SmartData::SmartObject(o), SEffectsHolder(o), tagAttribute(o.tagAttribute),
      worldPositionX(o.worldPositionX), worldPositionY(o.worldPositionY), worldOrientationY(o.worldOrientationY),
      tagText(o.tagText), nameAttribute(o.nameAttribute), attachedIds(o.attachedIds), attachedToId(o.attachedToId),
      position_x(o.position_x), position_y(o.position_y), position_z(o.position_z), orientation_x(o.orientation_x),
      orientation_y(o.orientation_y), orientation_z(o.orientation_z), rot_x(o.rot_x), rot_y(o.rot_y), rot_z(o.rot_z),
      rot_w(o.rot_w), roomId(o.roomId), animBase(o.animBase), effectList(o.effectList),
      projectileQueue(o.projectileQueue), unk160(o.unk160), field164(o.field164),
      animationRequestsOnce(o.animationRequestsOnce), animationRequestsLooping(o.animationRequestsLooping),
      field188(o.field188), visibilityState(o.visibilityState), visibilityTarget(o.visibilityTarget),
      fadeValue(o.fadeValue), appliedFadeValue(o.appliedFadeValue), fadeScale(o.fadeScale),
      appliedFadeScale(o.appliedFadeScale), unk1A0(o.unk1A0), fadeFlag(o.fadeFlag), appliedFadeFlag(o.appliedFadeFlag),
      unk1A8(o.unk1A8), visible(o.visible), gv_x(o.gv_x), gv_y(o.gv_y), gv_z(o.gv_z), groundHeight(o.groundHeight),
      groundCacheValid(o.groundCacheValid), visibilityLock(o.visibilityLock), wsA(o.wsA), wsB(o.wsB), wsC(o.wsC),
      wsD(o.wsD), shownInRoom(o.shownInRoom), notHeldByCutscene(o.notHeldByCutscene),
      sceneControlled(o.sceneControlled), lodClass(o.lodClass), unk244(o.unk244), unk248(o.unk248), unk24C(o.unk24C),
      unk250(o.unk250), areaId(o.areaId), animBaseCreated(o.animBaseCreated), isPlotDestination(o.isPlotDestination),
      isPlotGiver(o.isPlotGiver), mapNoteVisibleAttribute(o.mapNoteVisibleAttribute),
      eventScriptName(o.eventScriptName), eventScriptSet(o.eventScriptSet), disabledEvents(o.disabledEvents),
      eventListeners(o.eventListeners), currentScriptEvent(o.currentScriptEvent), redirectedEvent(o.redirectedEvent),
      aiLevel(o.aiLevel), aiLevelLock(o.aiLevelLock), objectTimer(o.objectTimer), destroyable(o.destroyable),
      destroyRequested(o.destroyRequested), immortal(o.immortal), plot(o.plot), active(o.active),
      alwaysVisible(o.alwaysVisible), previousCommand(o.previousCommand), commandQueue(o.commandQueue),
      currentActionQueue(o.currentActionQueue), scriptVariables(o.scriptVariables),
      lastHostileActor(o.lastHostileActor), reactionOverrideSet(o.reactionOverrideSet),
      reactionOverrideValue(o.reactionOverrideValue), groupId(o.groupId), teamId(o.teamId),
      originalTeamId(o.originalTeamId), interactionRadius(o.interactionRadius), field3D0(o.field3D0),
      commandResult(o.commandResult), blob(o.blob), room(o.room), manualPlacement(o.manualPlacement),
      deactivationPending(o.deactivationPending), savedUnavailableLodLevels(o.savedUnavailableLodLevels),
      savedModelLodLevel(o.savedModelLodLevel), unk42C(o.unk42C), unk42D(o.unk42D), unk42E(o.unk42E),
      mouseOver(o.mouseOver), dragSelectHighlight(o.dragSelectHighlight), registeredInWorld(o.registeredInWorld)
{
}
