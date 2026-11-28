#include "SmartData/ObserverNotification.h"
#include "SmartData/NoMemberLookup.h"
class CCCreature;
namespace SmartData
{
class PointerMemberLookup
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual bool vf08(unsigned int token);
};

class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    Attribute *Get();
    bool HasMember(unsigned int token);
    int pad0[13];
    PointerMemberLookup lookup;
};
} // namespace SmartData

// FUNCTION: 0x0062F5C0
template <>
bool SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int token)
{
    Attribute *a = Get();
    if (a != 0)
    {
        return a->lookup.vf08(token);
    }
    return false;
}
