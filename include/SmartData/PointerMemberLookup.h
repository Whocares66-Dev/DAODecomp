#pragma once
#include "SmartData/IAttribute.h"
namespace ECBase
{
class ECString;
}
extern ECBase::ECString g_emptyString;
namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;

template <class T> class PointerMemberLookup
{
  public:
    static void *FindMemberPolicy(T *, unsigned int)
    {
        return &g_nullAttribute;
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

template <class T> class PointerMemberLookup<T *>
{
  public:
    static void *FindMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->CallVirtualSlot0(id);
        }
        return &g_nullAttribute;
    }
    static bool HasMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->HasMember(id);
        }
        return false;
    }
    static void AddMemberPolicy(T **p, unsigned int id, SmartData::IAttribute *member)
    {
        if (*p != 0)
        {
            static_cast<IAttribute *>(*p)->AddMember(id, member);
        }
    }
    static void RemoveMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            static_cast<IAttribute *>(*p)->RemoveMember(id);
        }
    }
    static void SetMemberNamePolicy(T **p, const ECBase::ECString *name, unsigned int id)
    {
        if (*p != 0)
        {
            static_cast<IAttribute *>(*p)->SetMemberName(name, id);
        }
    }
    static unsigned int GetMemberIdPolicy(T **p, const ECBase::ECString *name)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->GetMemberId(name);
        }
        return 0;
    }
    ECBase::ECString *GetMemberNamePolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->GetMemberName(id);
        }
        return &g_emptyString;
    }
    static int GetMemberCountPolicy(T **p)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->GetMemberCount();
        }
        return 0;
    }
    static void *CreateMemberIteratorPolicy(T **p)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->CreateMemberIterator();
        }
        return 0;
    }
    static void *GetOwnerPolicy(T **p)
    {
        if (*p != 0)
        {
            return static_cast<IAttribute *>(*p)->GetOwner();
        }
        return 0;
    }
};
} // namespace SmartData
