namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver() {} int unk4; };
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer() {} int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver() {} virtual void OnNotify(void*); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup { public: virtual void* FindMember(); virtual ~NamedMemberLookup() {} };
class InternalStorage { public: virtual ~InternalStorage() {} int unk4[3]; };
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public L, public S { public: virtual void* FindMember(); virtual ~Attribute() {} };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject() {} };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*); char pad1[0x90]; };
class GUIFadeToBlackLoading : public GUIScene { public: GUIFadeToBlackLoading(const GUIFadeToBlackLoading& other) : GUIScene(other) { unkC0 = other.unkC0; } virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIFadeToBlackLoading(); virtual void OnShow(); bool unkC0; };
}
// FUNCTION: 0x00728960
void* GUI::GUIFadeToBlackLoading::Clone() { return new GUIFadeToBlackLoading(*this); }

