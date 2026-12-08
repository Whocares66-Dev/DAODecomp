#pragma once
#include "ECBase/ECString.h"
// the member lookup of an attribute holding an object id given explicitly
// (0x005D6400): GetMemberName is thiscall on the (empty) lookup
// (Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetMemberName
// 0x005D7060 passes this+0xC in ecx, &id and id), the first argument unused,
// the index as text in a function-local string
namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

template <class T> class ExplicitObjectIDMemberLookup
{
  public:
    ECBase::ECString *GetMemberName(void *array, T index);

    static void *FindMemberPolicy(T *, unsigned int)
    {
        return &SmartData::g_nullAttribute;
    }
    static bool HasMemberPolicy(T *, unsigned int)
    {
        return false;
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
    ECBase::ECString *GetMemberNamePolicy(T *val, unsigned int id)
    {
        return this->GetMemberName(val, static_cast<T>(id));
    }
    static int GetMemberCountPolicy(T *)
    {
        return 0;
    }
    static void *CreateMemberIteratorPolicy(T *)
    {
        return 0;
    }
    static void *GetOwnerPolicy(T *)
    {
        return 0;
    }
};
