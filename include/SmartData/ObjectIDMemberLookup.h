#pragma once
#include "CCObject.h"
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"

template <class T> class ObjectIDMemberLookup
{
  public:
    static SmartData::IAttribute *FindMemberPolicy(T *value, unsigned int token)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            return object->CallVirtualSlot0(token);
        }
        return &SmartData::g_nullAttribute;
    }

    static bool HasMemberPolicy(T value, unsigned int id)
    {
        CCObject *object = g_clientExoApp->GetObjectById(value);
        if (object != 0)
        {
            return object->HasMember(id);
        }
        return false;
    }

    static void AddMemberPolicy(T *value, unsigned int id, SmartData::IAttribute *member)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            object->AddMember(id, member);
        }
    }

    static void RemoveMemberPolicy(T *value, unsigned int id)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            object->RemoveMember(id);
        }
    }

    static void SetMemberNamePolicy(T *value, const ECBase::ECString *name, unsigned int id)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            object->SetMemberName(name, id);
        }
    }

    static unsigned int GetMemberIdPolicy(T value, const ECBase::ECString *name)
    {
        CCObject *object = g_clientExoApp->GetObjectById(value);
        if (object != 0)
        {
            return object->GetMemberId(name);
        }
        return 0;
    }

    static ECBase::ECString *GetMemberNamePolicy(T value, unsigned int id)
    {
        CCObject *object = g_clientExoApp->GetObjectById(value);
        if (object != 0)
        {
            return object->GetMemberName(id);
        }
        return &g_emptyString;
    }

    static int GetMemberCountPolicy(T *value)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            return object->GetMemberCount();
        }
        return 0;
    }

    static SmartData::MemberIteratorImpl *CreateMemberIteratorPolicy(T *value)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            return object->CreateMemberIterator();
        }
        return 0;
    }

    static void *GetOwnerPolicy(T *value)
    {
        CCObject *object = Resolve(value);
        if (object != 0)
        {
            return object->GetOwner();
        }
        return 0;
    }

  private:
    static CCObject *Resolve(T *value)
    {
        T objectId = *value;
        return g_clientExoApp->GetObjectById(objectId);
    }
};

namespace SmartData
{
namespace Detail
{
template <class T> struct LookupQuery<ObjectIDMemberLookup, T>
{
    template <class Attr> static bool HasMember(Attr *a, unsigned int id)
    {
        return ObjectIDMemberLookup<T>::HasMemberPolicy(a->Get(), id);
    }
    template <class Attr> static unsigned int GetMemberId(Attr *a, const ECBase::ECString *name)
    {
        return ObjectIDMemberLookup<T>::GetMemberIdPolicy(a->Get(), name);
    }
    template <class Attr> static ECBase::ECString *GetMemberName(Attr *a, unsigned int id)
    {
        return ObjectIDMemberLookup<T>::GetMemberNamePolicy(a->Get(), id);
    }
};
} // namespace Detail
} // namespace SmartData
