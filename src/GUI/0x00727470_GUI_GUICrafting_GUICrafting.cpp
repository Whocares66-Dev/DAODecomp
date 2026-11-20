namespace ECBase {
struct unk_ptr;
template<class T> class ECDynArray { public: void DestroyAll(char); };
template<class T> struct ECHashParams;
template<class K, class V, class P> struct ECHashMap;
}
class Stub { public: void* GetAddress_0xC(); };
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace GUI { struct Recipe; }
namespace SmartData {
struct IndexedPointerMemberLookup; struct NoMemberLookup; struct NamedMemberLookup; struct InternalStorage; struct ObserverNotification; class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class Lookup, class Storage, class Notify> class Attribute { public: ~Attribute(); int pad[4]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); virtual ~Attribute(); };
}
namespace Messages {
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); char pad[0x10]; };

class MessageReceiver { public: virtual void GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class MessageObserver : public MessageReceiver, public Observer {};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 virtual ~GUIScene(); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void OnNotify(void*);
 char pad0[0xc0 - 0x24];
};
class GUICrafting : public GUIScene {
public:
 virtual void GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUICrafting(); virtual void OnShow(); virtual void Close();
 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr0C0;
 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr0D0;
};
}
// FUNCTION: 0x00727470
GUI::GUICrafting::~GUICrafting() {
 ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr0D0)->GetAddress_0xC())->DestroyAll(0);
}

