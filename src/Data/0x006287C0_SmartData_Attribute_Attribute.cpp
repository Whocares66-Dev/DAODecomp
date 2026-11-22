#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace Messages {

}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x006287C0
SmartData::Attribute::~Attribute()
{
}
