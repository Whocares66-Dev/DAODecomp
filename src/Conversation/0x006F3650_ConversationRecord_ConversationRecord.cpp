class ConversationLine;
namespace ECBase { template<class T> class ECDynArray { public: void DestroyAll(char); }; template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad[1]; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; };
class Observable { public: virtual ~Observable(); int pad[13]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class IndexedPointerMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
template<> class Attribute<ECBase::ECDynArray<ConversationLine*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: ~Attribute(); ECBase::ECDynArray<ConversationLine*>* Get(); int pad[7]; };
}
class ConversationRecord : public SmartData::SmartObject { public: SmartData::Attribute<ECBase::ECDynArray<ConversationLine*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> lines; virtual ~ConversationRecord(); };
// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord() { lines.Get()->DestroyAll(0); }
