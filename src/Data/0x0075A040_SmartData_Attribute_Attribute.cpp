#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual int FindMember(unsigned int id);
    virtual ~IAttribute() {}
};

class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual int FindMember(unsigned int id) = 0;
    virtual ~Attribute();
};
}

class Ability;

// FUNCTION: 0x0075A040
template <>
SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
