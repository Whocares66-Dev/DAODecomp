#include "Stub.h"
#include "SmartData/ObserverNotification.h"
namespace std
{
template <class T> class vector
{
  public:
    bool operator!=(const void *other) const;
    int pad[3];
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void *operator=(void *other);
};
} // namespace ECBase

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
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void *Set(void *value);
    int unk04[2];
    int pad0C[4];
};
} // namespace SmartData

// FUNCTION: 0x004ACA00
template <>
void *SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::Set(void *value)
{
    if (((std::vector<unsigned int> *)((char *)this + 0xc))->operator!=(value))
    {
        ((ECBase::ECDynArray<int> *)((char *)this + 0xc))->operator=(value);
        ((Stub *)((char *)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
