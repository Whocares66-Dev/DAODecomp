#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember(unsigned int id) = 0;
    virtual ~IAttribute() {}
};

class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember(unsigned int id);
    virtual ~Attribute();
};
}

// FUNCTION: 0x0060C180
template <>
SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
