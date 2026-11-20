namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
class Observable { public: virtual ~Observable(); int unk4[2]; };
}
namespace ECBase { template<class T> class ECDynArray; template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
class ObjectIDArrayMemberLookup;
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class U,class V,class W> class Attribute { public: ~Attribute(); int unk[7]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2c[11]; };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual void OnNotify(void*); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); int unk58[26]; };
class GUIItemUpgrade : public GUIScene { public: virtual ~GUIItemUpgrade(); virtual void OnShow(); virtual void Close(); SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC0, attrDC; };
}
// FUNCTION: 0x007301A0
GUI::GUIItemUpgrade::~GUIItemUpgrade() {}

