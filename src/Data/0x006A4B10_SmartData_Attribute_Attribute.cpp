#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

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
    virtual ~Attribute();
};
}

class Inventory;

// FUNCTION: 0x006A4B10
template <>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
