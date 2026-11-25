#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class K> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class CustomStorage {}; class ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: ~Attribute(); int pad[4]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); };
class Observable { public: virtual ~Observable(); int pad[13]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification>, public Observable { public: virtual ~SmartObject(); virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); };
}

class TlkString {};
namespace GUI {

template<class T> class AppearanceSlider {};
template<> class AppearanceSlider<float> : public SmartData::SmartObject {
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


