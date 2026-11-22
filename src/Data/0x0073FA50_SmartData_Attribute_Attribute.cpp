#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

class Backpack;

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute() {}
};

template <>
class Attribute<Backpack*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x0073FA50
SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
