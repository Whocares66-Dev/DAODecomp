namespace ECBase { template<class T> class ECDynArray {}; class ECString {}; template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct IndexedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: ~Attribute(); int pad[7]; };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
}
namespace Messages { class Observable { public: virtual ~Observable(); int pad[3]; }; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); virtual ~Attribute(); int pad[3]; };
}
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone()=0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad; };
class Observer { public: virtual void OnNotify(void*)=0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); void* observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
}
namespace SmartData { class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); }; }
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual ~GUIScene(); virtual void OnNotify(void*); virtual void OnShow(); virtual void Close(); virtual void Hide(); char pad0[0xc0-sizeof(SmartData::SmartObject)]; };
class GUIScreenshots : public GUIScene { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIScreenshots(); virtual void OnShow(); virtual void Close();
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC0,attrDC;
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrF8,attr114,attr130;
}; }
// FUNCTION: 0x00721610
GUI::GUIScreenshots::~GUIScreenshots() {}


