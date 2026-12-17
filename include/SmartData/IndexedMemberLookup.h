#pragma once
#include "ECBase/ECString.h"
#include "SmartData/MemberIteratorImpl.h"
// The member lookup of array attributes (Attribute<ECDynArray<T>,
// IndexedMemberLookup>): no data; the value of such an attribute is at +0xC,
// after IAttribute (+0) and ObserverNotification (+4), within its 0x1C bytes
// (CCCreature::classRanks). GetMemberName: thiscall on the (empty)
// lookup, the array unused, the index as text (0x005DFE40, ret 8; its callers
// 0x005DFEC0 and 0x005E06E0 pass the lookup at this+0xC in ecx).
namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;

template <class T> class ArrayMemberIteratorImpl : public MemberIteratorImpl
{
  public:
    ArrayMemberIteratorImpl()
    {
    }
    virtual void MoveNext()
    {
        ++index;
    }
    virtual bool IsValid();
    virtual unsigned int GetKey()
    {
        return index;
    }
    virtual IAttribute *GetValue();
    T *container;
    int index;
};

template <class A> class IndexedMemberLookup
{
  public:
    ECBase::ECString *GetMemberName(A *array, int index);

    static void *FindMemberPolicy(A *array, unsigned int index)
    {
        if (array->size() > index)
        {
            return static_cast<void *>(&(*array)[index]);
        }
        return &g_nullAttribute;
    }
    static bool HasMemberPolicy(A *array, unsigned int index)
    {
        return index < array->size();
    }
    static void AddMemberPolicy(A *, unsigned int, SmartData::IAttribute *)
    {
    }
    static void RemoveMemberPolicy(A *, unsigned int)
    {
    }
    static void SetMemberNamePolicy(A *, const ECBase::ECString *, unsigned int)
    {
    }
    static unsigned int GetMemberIdPolicy(A *, const ECBase::ECString *name)
    {
        return static_cast<unsigned int>(name->WideToLongSigned());
    }
    ECBase::ECString *GetMemberNamePolicy(A *array, unsigned int index)
    {
        return this->GetMemberName(array, static_cast<int>(index));
    }
    static int GetMemberCountPolicy(A *array)
    {
        return static_cast<int>(array->size());
    }
    static MemberIteratorImpl *CreateMemberIteratorPolicy(A *array)
    {
        typedef ArrayMemberIteratorImpl<A> Impl;
        Impl *it = static_cast<Impl *>(::operator new(sizeof(Impl)));
        if (it != 0)
        {
            it->Impl::ArrayMemberIteratorImpl();
            it->container = array;
            it->index = 0;
            return it;
        }
        return 0;
    }
    static void *GetOwnerPolicy(A *)
    {
        return 0;
    }
};

template <class A> ECBase::ECString *IndexedMemberLookup<A>::GetMemberName(A *, int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

template <class T> bool ArrayMemberIteratorImpl<T>::IsValid()
{
    return index >= 0 && index < (int)container->size();
}

template <class T> IAttribute *ArrayMemberIteratorImpl<T>::GetValue()
{
    return &(*container)[index];
}
} // namespace SmartData
