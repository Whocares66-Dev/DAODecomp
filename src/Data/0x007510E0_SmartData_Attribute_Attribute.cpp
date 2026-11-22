#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace Messages {
class Observable {
public:
    Observable() { unk0C = 0; unk08 = 0; }
    virtual ~Observable();
    virtual void AddObserver();
    int unk08;
    int unk0C;
};
}
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification : public Messages::Observable {};
class IAttribute { public: virtual void FindMember(); };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(void* unused);
};
}
// FUNCTION: 0x007510E0
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::Attribute(void* unused) {}

