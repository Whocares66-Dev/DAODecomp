#pragma once
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"

// The Objects token root resolves the requested key as an object id.
// GetMemberName (0x005D7060) passes the address of that key and the key itself.
template <class T> class ExplicitObjectIDMemberLookup
{
  public:
    ECBase::ECString *GetMemberName(T *, T index);

    static SmartData::IAttribute *FindMemberPolicy(T *, unsigned int id);
    static bool HasMemberPolicy(T *, unsigned int id);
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
    ECBase::ECString *GetMemberNamePolicy(T *, T id)
    {
        return this->GetMemberName(&id, id);
    }
    static int GetMemberCountPolicy(T *)
    {
        return 0;
    }
    static SmartData::MemberIteratorImpl *CreateMemberIteratorPolicy(T *)
    {
        return 0;
    }
    static void *GetOwnerPolicy(T *)
    {
        return 0;
    }
};
