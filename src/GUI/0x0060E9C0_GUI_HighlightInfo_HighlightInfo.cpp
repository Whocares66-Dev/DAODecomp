namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(); };
}
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N { public: virtual void FindMember(); virtual ~Attribute(); int unk8; T value; };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2C[11]; };
}
namespace GUI {
class HighlightInfo : public SmartData::SmartObject { public: virtual ~HighlightInfo(); SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk58; SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk68; };
}
// FUNCTION: 0x0060E9C0
GUI::HighlightInfo::~HighlightInfo() {}

