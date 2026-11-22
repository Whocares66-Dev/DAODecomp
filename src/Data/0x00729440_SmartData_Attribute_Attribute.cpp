#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int id) = 0;
    virtual ~IAttribute() {}
};

class ExplicitObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int id);
};
}

// FUNCTION: 0x00729440
SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
