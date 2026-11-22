#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

class MapLocation;

// FUNCTION: 0x007C5590
template <>
SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
