namespace Messages {
class MessageReceiver { public: virtual void GetClassInfo(); int unk4; };
class Observer { public: virtual void OnNotify(void*); int pad[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); };
}
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); };
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: SmartObject(); };
}
namespace GUI { class GUIManager : public SmartData::SmartObject { public: GUIManager(void* other); virtual void GetClassInfo(); virtual ~GUIManager(); }; }
// FUNCTION: 0x005229F0
GUI::GUIManager::GUIManager(void* other) {}
