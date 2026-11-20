namespace Messages {
class Observable { public: virtual ~Observable(); };
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer {};
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); };
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class M, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnNotify(void*); int pad0[(0xC0-0x24)/4]; };
class GUITactics : public GUIScene { public: GUITactics(const GUITactics& other) : GUIScene(other) { showCount = other.showCount; } virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUITactics(); unsigned int showCount; };
}
// FUNCTION: 0x0072DBD0
void* GUI::GUITactics::Clone() { return new GUITactics(*this); }



