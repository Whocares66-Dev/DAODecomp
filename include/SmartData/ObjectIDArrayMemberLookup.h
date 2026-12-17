#pragma once
#include "SmartData/NullAttribute.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "ObjectIDArrayIteratorImpl.h"

// The member lookup of an attribute holding an array of object ids
// (CCItem::runeSlots, Attribute<ECDynArray<unsigned int>,
// ObjectIDArrayMemberLookup>, constructed by 0x00635000): no data.
// GetMemberName (0x00631990, one body for the unsigned int array): thiscall on
// the lookup (Attribute::GetMemberName 0x00631A10 loads ecx = the attribute +
// 0xC before the call), the array unused, the index as text.

template <class T> class ObjectIDArrayMemberLookup
{
  public:
    ECBase::ECString *GetMemberName(T *array, unsigned int index);

    static SmartData::IAttribute *FindMemberPolicy(T *array, unsigned int token)
    {
        if (token < array->InlineSize())
        {
            CCObject *obj = g_clientExoApp->GetObjectById((*array)[token]);
            if (obj)
            {
                return obj;
            }
        }
        return &SmartData::g_nullAttribute;
    }
    static bool HasMemberPolicy(T *array, unsigned int index)
    {
        return index < array->size();
    }
    static void AddMemberPolicy(T *, unsigned int, SmartData::IAttribute *)
    {
    }
    static void RemoveMemberPolicy(T *, unsigned int)
    {
    }
    static void SetMemberNamePolicy(T *, const ECBase::ECString *, unsigned int)
    {
    }
    static unsigned int GetMemberIdPolicy(T *, const ECBase::ECString *name)
    {
        return static_cast<unsigned int>(name->WideToLongSigned());
    }
    ECBase::ECString *GetMemberNamePolicy(T *array, unsigned int index)
    {
        return this->GetMemberName(array, index);
    }
    static int GetMemberCountPolicy(T *array)
    {
        return static_cast<int>(array->size());
    }
    static SmartData::MemberIteratorImpl *CreateMemberIteratorPolicy(T *array)
    {
        return new ObjectIDArrayIteratorImpl(array);
    }
    static void *GetOwnerPolicy(T *)
    {
        return 0;
    }
};

// Out of line in the exe (folded at 0x00403C70); callers do not see the body.
template <>
ECBase::ECDynArray<unsigned int> *SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                                                       ObjectIDArrayMemberLookup>::GetValueAddressForChange();
