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
};

// FUNCTION: 0x007359F0
template <>
float Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::Get()
{
    return storage->vf00();
}
}
