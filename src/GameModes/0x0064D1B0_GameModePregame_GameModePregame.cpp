namespace std {
template<class T> struct vector { int pad[4]; ~vector(); };
struct wstring { int pad[7]; };
}
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
template<class T> struct ECDynArray {};
struct ECString {};
}
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct IndexedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; class IAttribute { public: virtual void* FindMember(); virtual ~IAttribute(); };
template<class T, class A, class B, class C> class Attribute { public: int pad[4]; ~Attribute(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
 virtual ~Attribute();
 virtual void* FindMember();
};
}
namespace Messages {
class Observable { public: virtual ~Observable(); };
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad4; };
class Observer { public: virtual void OnNotify(void*); char pad[0x10]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {};
}
class GameMode : public SmartData::SmartObject { public: virtual ~GameMode(); char pad[0x84 - sizeof(SmartData::SmartObject)]; };
class GameModePregame : public GameMode {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GameModePregame();
 int field84, field88;
 SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member8C;
 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> member9C;
 int padAC[3];
 std::vector<std::wstring> memberB8;
};
// FUNCTION: 0x0064D1B0
GameModePregame::~GameModePregame() {}


