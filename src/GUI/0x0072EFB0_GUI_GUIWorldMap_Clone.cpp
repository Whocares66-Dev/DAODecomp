namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); void* observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); };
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
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual ~GUIScene(); virtual void OnNotify(void*); int pad[(0x58-sizeof(SmartData::SmartObject))/4]; };
class GUIWorldMap : public GUIScene { public: GUIWorldMap(const GUIWorldMap& other) : GUIScene(other) {} virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIWorldMap(); virtual void Close(); int pad[(0xc0-sizeof(GUIScene))/4]; };
}
// FUNCTION: 0x0072EFB0
void* GUI::GUIWorldMap::Clone() { return new GUIWorldMap(*this); }
