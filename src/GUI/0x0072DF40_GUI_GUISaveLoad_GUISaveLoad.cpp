namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observable { public: virtual ~Observable(); };
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); Observable* observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); virtual ~Attribute(); };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*); };
class GUISaveLoad : public GUIScene { public: virtual ~GUISaveLoad(); virtual void Close(); };
}
// FUNCTION: 0x0072DF40
GUI::GUISaveLoad::~GUISaveLoad() {}
