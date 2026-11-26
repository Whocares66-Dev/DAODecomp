#include "SmartData/ObserverNotification.h"
namespace Stub {
class Holder {
public:
    unsigned char GetByte_0xC();
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    double GetNumber();
};
}

// FUNCTION: 0x007358E0
template <>
double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)reinterpret_cast<Stub::Holder*>(this)->GetByte_0xC();
}
