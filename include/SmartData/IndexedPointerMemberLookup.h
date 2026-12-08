#pragma once
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/MemberIteratorImpl.h"
class ItemLocation;
namespace ECBase
{
template <class T> class ECDynArray;
}
namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;

template <class T> class PointerArrayMemberIteratorImpl : public MemberIteratorImpl
{
  public:
    PointerArrayMemberIteratorImpl()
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
    union {
        T *view;
        ItemLocation *location;
    }; // +4
    int index; // +8
};

template <class A> struct IndexedPointerObjectTraits
{
    static int Count(A *obj)
    {
        return obj->CountItems();
    }
    static SmartData::IAttribute *GetAt(A *obj, unsigned int index)
    {
        return obj->GetItemAttributeByIndex(static_cast<int>(index));
    }
};

// An array of attribute pointers: the vector's count, and the pointer at the
// index (s_default's past the end) as its attribute, 0 for a null one.
template <class E> struct IndexedPointerObjectTraits<ECBase::ECDynArray<E> >
{
    static int Count(ECBase::ECDynArray<E> *v)
    {
        return (int)v->size();
    }
    static SmartData::IAttribute *GetAt(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return 0;
    }
};

// the member lookup over an array of pointers
// (Attribute<ECDynArray<PRCInstalledContent*>, IndexedPointerMemberLookup, ...>
// 0x004AB920 GetMemberName; CCPlaceable and Store attributes). GetMemberName is
// one out-of-line body per array type: thiscall on the (empty) lookup, the
// array unused, the index as text in a function-local string.
template <class A> class IndexedPointerMemberLookup
{
  public:
    ECBase::ECString *GetMemberName(A *array, unsigned int index);
    int GetMemberId(const ECBase::ECString *name); // 0x007268E0: the name text as a signed number

    static __forceinline void *FindMemberPolicy(A *array, unsigned int index)
    {
        if (index < array->InlineSize())
        {
            typename A::value_type &element = (*array)[index];
            if (element != 0)
            {
                return static_cast<IAttribute *>(element);
            }
            return 0;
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
        return this->GetMemberName(array, index);
    }
    static int GetMemberCountPolicy(A *array)
    {
        return static_cast<int>(array->size());
    }
    static void *CreateMemberIteratorPolicy(A *array)
    {
        typedef PointerArrayMemberIteratorImpl<A> Impl;
        Impl *it = static_cast<Impl *>(::operator new(sizeof(Impl)));
        if (it != 0)
        {
            it->Impl::PointerArrayMemberIteratorImpl();
            it->view = array;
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

// A pointer-valued attribute (Attribute<Backpack *, IndexedPointerMemberLookup>):
// the same lookup over the pointed-to collection. Its own class, no base: the
// exe's RTTI has IndexedPointerMemberLookup<Backpack *> and no
// IndexedPointerMemberLookup<Backpack> (0x0073F870 GetMemberName).
template <class A> class IndexedPointerMemberLookup<A *>
{
  public:
    ECBase::ECString *GetMemberName(A *object, unsigned int index);

    static void *FindMemberPolicy(A **p, unsigned int index)
    {
        A *obj = *p;
        if (obj != 0)
        {
            unsigned int count = static_cast<unsigned int>(IndexedPointerObjectTraits<A>::Count(obj));
            if (index < count)
            {
                return IndexedPointerObjectTraits<A>::GetAt(obj, index);
            }
        }
        return &g_nullAttribute;
    }
    static bool HasMemberPolicy(A **p, unsigned int index)
    {
        A *obj = *p;
        if (obj != 0)
        {
            return index < static_cast<unsigned int>(IndexedPointerObjectTraits<A>::Count(obj));
        }
        return false;
    }
    static void AddMemberPolicy(A **, unsigned int, SmartData::IAttribute *)
    {
    }
    static void RemoveMemberPolicy(A **, unsigned int)
    {
    }
    static void SetMemberNamePolicy(A **, const ECBase::ECString *, unsigned int)
    {
    }
    static unsigned int GetMemberIdPolicy(A **, const ECBase::ECString *name)
    {
        return static_cast<unsigned int>(name->WideToLongSigned());
    }
    ECBase::ECString *GetMemberNamePolicy(A **p, unsigned int index)
    {
        return this->GetMemberName(*p, index);
    }
    static int GetMemberCountPolicy(A **p)
    {
        A *obj = *p;
        if (obj != 0)
        {
            return IndexedPointerObjectTraits<A>::Count(obj);
        }
        return 0;
    }
    static void *CreateMemberIteratorPolicy(A **p)
    {
        A *obj = *p;
        if (obj != 0)
        {
            typedef PointerArrayMemberIteratorImpl<A> Impl;
            Impl *it = static_cast<Impl *>(::operator new(sizeof(Impl)));
            if (it != 0)
            {
                it->Impl::PointerArrayMemberIteratorImpl();
                it->view = obj;
                it->index = 0;
                return it;
            }
        }
        return 0;
    }
    static void *GetOwnerPolicy(A **)
    {
        return 0;
    }
};
} // namespace SmartData
