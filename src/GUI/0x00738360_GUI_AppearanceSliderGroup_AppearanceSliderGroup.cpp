namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); int unk4[13]; };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
class TlkString;
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class U,class V,class W> class Attribute { public: ~Attribute(); int unk0[13]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject { public: virtual ~AppearanceSliderGroup(); SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk58; SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk8C; };
}
// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup() {}
