#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
};
}

namespace ECBase {
class ECString {};
}

namespace Messages {

}

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

class IAttribute {
public:
    virtual ~IAttribute() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x00696950
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
