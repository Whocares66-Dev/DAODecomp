#include "SmartData/ObserverNotification.h"
namespace SmartData
{
class NoMemberLookup
{
};

class CustomStorage
{
  public:
    virtual float vf00();
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    char pad0[0xc];
    CustomStorage *storage;
    float Get();
    bool HasMember(unsigned int key);
};

// FUNCTION: 0x00735AB0
template <> bool Attribute<float, NoMemberLookup, CustomStorage, ObserverNotification>::HasMember(unsigned int key)
{
    Get();
    return false;
}
} // namespace SmartData
