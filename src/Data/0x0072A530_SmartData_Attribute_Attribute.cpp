#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
class CCCreature;

namespace Messages {

}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

// FUNCTION: 0x0072A530
template <>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
