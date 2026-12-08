#pragma once
#include "ECBase/ECDynArray.h"

#include <xutility>

#include "SmartData/MemberIteratorImpl.h"

class ObjectIDArrayIteratorImpl : public SmartData::MemberIteratorImpl
{
  public:
    ObjectIDArrayIteratorImpl();
    __forceinline ObjectIDArrayIteratorImpl(ECBase::ECDynArray<unsigned int> *owner) : arr(owner), index(0)
    {
    }
    virtual void MoveNext();       /* override slot 1, not yet matched, named after
                                      SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned
                                      int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned
                                      int>>>::MoveNext */
    virtual bool IsValid();        // override slot 2, matched, 0x007267D0
    virtual unsigned int GetKey(); /* override slot 3, not yet matched, named after
                                      SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned
                                      int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned
                                      int>>>::GetKey */
    virtual SmartData::IAttribute *GetValue(); // override slot 4, matched, 0x00631A60
    virtual ~ObjectIDArrayIteratorImpl()
    {
    }
    ECBase::ECDynArray<unsigned int> *arr;
    int index;
};
