// Candidate for 0x007562E0 CCItem::RemoveProperty. Check: python
// tools/daocheck.py <this file>

#include "SmartData/ObserverNotification.h"
namespace SmartData
{
class NoMemberLookup
{
};
class InternalStorage
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    Attribute(const T &v) throw();
    ~Attribute();
};
} // namespace SmartData

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    IntAttr;

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    bool Contains(const void *v);
    int IndexOf(const void *v);
    void RemoveAt(unsigned int index);
    int pad[4];
};
} // namespace ECBase

namespace std
{
template <class T> class vector
{
  public:
    void RemoveAt(unsigned int index);
};
} // namespace std

class PropList
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    void *GetAddress_0xC();
    int pad[(0x1C - 4) / 4];
};

class ItemLocation
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28(void *item);
};

class LocRef
{
  public:
    ItemLocation *p;
    bool IsSet() const
    {
        return p != 0;
    }
    ItemLocation *Get() const
    {
        return this->p;
    }
    operator bool() const
    {
        return p != 0;
    }
    ItemLocation *operator->() const
    {
        return p;
    }
};

class CCItem
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    int pad0[(0x4E8 - 4) / 4];
    union {
        int locId;
        ItemLocation *location;
    };
    int pad1[(0x680 - 0x4EC) / 4];
    PropList properties;
    PropList propertyPowers;
    ECBase::ECDynArray<unsigned int> propertyEffectIds;
    ECBase::ECDynArray<unsigned int> propertyVfxIds;
    void RemoveProperty(int propertyId);
    ItemLocation *GetLocation()
    {
        return location;
    }
};

// FUNCTION: 0x007562E0
void CCItem::RemoveProperty(int propertyId)
{
    int buf[4];
    IntAttr *a = (IntAttr *)buf;
    a->IntAttr::Attribute(propertyId);
    void *dyn = properties.GetAddress_0xC();
    bool found = ((ECBase::ECDynArray<IntAttr> *)dyn)->Contains(a);
    a->IntAttr::~Attribute();
    if (found)
    {
        unsigned int index;
        a->IntAttr::Attribute(propertyId);
        index = ((ECBase::ECDynArray<IntAttr> *)dyn)->IndexOf(a);
        a->IntAttr::~Attribute();
        ((std::vector<IntAttr> *)properties.GetAddress_0xC())->RemoveAt(index);
        properties.vf24();
        ((std::vector<IntAttr> *)propertyPowers.GetAddress_0xC())->RemoveAt(index);
        propertyPowers.vf24();
        propertyEffectIds.RemoveAt(index);
        propertyVfxIds.RemoveAt(index);
        if (location != 0)
            ((ItemLocation *volatile &)location)->vf28(this);
        vf64();
    }
}
