#pragma once
#include "SmartData/IAttribute.h"
#include "SmartData/NoMemberLookup.h"
namespace SmartData
{
template <class T> class PointerMemberLookup : public NoMemberLookup<T>
{
};

template <class T> class PointerMemberLookup<T *>
{
  public:
    static IAttribute *FindMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return (*p)->CallVirtualSlot0(id);
        }
        return &g_nullAttribute;
    }
    static bool HasMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return (*p)->HasMember(id);
        }
        return false;
    }
    static void AddMemberPolicy(T **p, unsigned int id, SmartData::IAttribute *member)
    {
        if (*p != 0)
        {
            (*p)->AddMember(id, member);
        }
    }
    static void RemoveMemberPolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            (*p)->RemoveMember(id);
        }
    }
    static void SetMemberNamePolicy(T **p, const ECBase::ECString *name, unsigned int id)
    {
        if (*p != 0)
        {
            (*p)->SetMemberName(name, id);
        }
    }
    static unsigned int GetMemberIdPolicy(T **p, const ECBase::ECString *name)
    {
        if (*p != 0)
        {
            return (*p)->GetMemberId(name);
        }
        return 0;
    }
    ECBase::ECString *GetMemberNamePolicy(T **p, unsigned int id)
    {
        if (*p != 0)
        {
            return (*p)->GetMemberName(id);
        }
        return &g_emptyString;
    }
    static int GetMemberCountPolicy(T **p)
    {
        if (*p != 0)
        {
            return (*p)->GetMemberCount();
        }
        return 0;
    }
    static MemberIteratorImpl *CreateMemberIteratorPolicy(T **p)
    {
        if (*p != 0)
        {
            return (*p)->CreateMemberIterator();
        }
        return 0;
    }
    static void *GetOwnerPolicy(T **p)
    {
        if (*p != 0)
        {
            return (*p)->GetOwner();
        }
        return 0;
    }
};
} // namespace SmartData
