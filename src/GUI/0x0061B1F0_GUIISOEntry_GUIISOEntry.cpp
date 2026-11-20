namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad[1]; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); int pad[13]; };
}
namespace ECBase { class ECString; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> { public: int pad[10]; ~Attribute(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class GUIISOEntry : public SmartData::SmartObject { public: SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58, attr80; virtual ~GUIISOEntry(); };
// FUNCTION: 0x0061B1F0
GUIISOEntry::~GUIISOEntry() {}
