namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int unk4[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); virtual ~Attribute(); int unk8[2]; };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual ~GUIScene(); virtual void OnNotify(void*); char unk2C[0xC0-0x2C]; };
class GUIBookback : public GUIScene { public: virtual ~GUIBookback(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); SmartData::Attribute<bool> attr0C0; SmartData::Attribute<bool> attr0D0; };
}
// FUNCTION: 0x00717150
GUI::GUIBookback::~GUIBookback() {}

