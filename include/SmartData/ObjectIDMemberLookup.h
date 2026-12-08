#pragma once
namespace ECBase
{
class ECString;
}
extern ECBase::ECString g_emptyString;
namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

template <class T> class ObjectIDMemberLookup
{
  public:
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
    static unsigned int GetMemberIdPolicy(T *, const ECBase::ECString *)
    {
        return 0;
    }
    ECBase::ECString *GetMemberNamePolicy(T *, unsigned int)
    {
        return &g_emptyString;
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
