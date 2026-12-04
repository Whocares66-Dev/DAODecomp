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
    static void AddMemberPolicy(T *, unsigned int, void *)
    {
    }
    static void RemoveMemberPolicy(T *, unsigned int)
    {
    }
    static void SetMemberNamePolicy(T *, void *, unsigned int)
    {
    }
    static unsigned int GetMemberIdPolicy(T *, void *)
    {
        return 0;
    }
    void *GetMemberNamePolicy(T *, unsigned int)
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
