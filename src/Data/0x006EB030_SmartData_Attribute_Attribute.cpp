#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x006EB030
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
