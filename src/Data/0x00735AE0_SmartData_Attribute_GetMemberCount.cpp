#include "SmartData/ObserverNotification.h"
namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};


class Member {
public:
    virtual float vf00();
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int GetMemberCount();
    int pad0[3];
    Member* member;
};
}

// FUNCTION: 0x00735AE0
template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    member->vf00();
    return 0;
}
