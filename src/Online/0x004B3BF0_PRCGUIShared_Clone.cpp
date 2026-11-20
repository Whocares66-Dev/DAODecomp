void* operator_new(unsigned int size);
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*) = 0; virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int unk4, unk8, unkC, unk10; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver(); virtual void OnNotify(void*); };
}
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute;
class NamedMemberLookup { public: virtual void* FindMember(); virtual ~NamedMemberLookup(); };
class InternalStorage { public: virtual ~InternalStorage(); };
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public L, public S { public: virtual void* FindMember(); virtual ~Attribute(); int unk8; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: SmartObject(const SmartObject&); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int pad28[(0x58-0x28)/4]; };
}
class PRCGUIShared : public SmartData::SmartObject { public: PRCGUIShared(const PRCGUIShared& src) : SmartObject(src) { flag58 = src.flag58; } virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); unsigned char flag58; };
// FUNCTION: 0x004B3BF0
void* PRCGUIShared::Clone() { return new PRCGUIShared(*this); }
