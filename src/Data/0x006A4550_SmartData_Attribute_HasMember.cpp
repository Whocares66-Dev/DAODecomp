#include "SmartData/ObserverNotification.h"
class AbilityInstance;

namespace SmartData
{
class PointerMemberLookup
{
};
class InternalStorage
{
};

class MemberHolder
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual bool HasMember(unsigned int key);
};

class Owner
{
  public:
    int pad[7];
    MemberHolder holder;
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    Owner *Get();
    bool HasMember(unsigned int key);
};
} // namespace SmartData

// FUNCTION: 0x006A4550
template <>
bool SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    SmartData::Owner *p = Get();
    if (p != 0)
    {
        return p->holder.HasMember(key);
    }
    return false;
}
