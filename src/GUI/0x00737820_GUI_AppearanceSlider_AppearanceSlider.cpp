namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void Unk20() {} int pad[13]; }; class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class CustomStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: ~Attribute(); int pad[4]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* FindMember(); virtual void Unk(); };
class SmartObject { public: ~SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); int pad[1]; };
}
namespace Messages { class MessageObserver { public: virtual void OnNotify() {} int pad[4]; }; }
class TlkString {};
namespace GUI {

template<class T> class AppearanceSlider {};
template<> class AppearanceSlider<float> : public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>, public SmartData::IAttribute {
public:
 virtual ~AppearanceSlider();
 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr58;
 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr68;
 int pad78[9];
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::CustomStorage,SmartData::ObserverNotification> attr9c;
 int padac;
 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrb0, attrc0;
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrd0, attre0;
};
}
// FUNCTION: 0x00737820
GUI::AppearanceSlider<float>::~AppearanceSlider() {}


