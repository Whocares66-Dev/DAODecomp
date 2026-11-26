#include "SmartData/ObserverNotification.h"
namespace SmartData {
class NoMemberLookup {};

class CustomStorage {
public:
    virtual float vf00();
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    CustomStorage* storage;
    float Get();
    int GetMemberId(int a);
};

// FUNCTION: 0x00735AC0
template <>
int Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::GetMemberId(int a)
{
    Get();
    return 0;
}
}
