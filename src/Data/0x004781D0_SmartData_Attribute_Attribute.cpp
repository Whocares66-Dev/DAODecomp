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

template <>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x004781D0
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
