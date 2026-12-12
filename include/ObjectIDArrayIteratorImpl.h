#pragma once
#include "ECBase/ECDynArray.h"

#include "SmartData/MemberIteratorImpl.h"

class ObjectIDArrayIteratorImpl : public SmartData::MemberIteratorImpl
{
  public:
    explicit ObjectIDArrayIteratorImpl(ECBase::ECDynArray<unsigned int> *owner) : arr(owner), index(0)
    {
    }
    // Slots 1 through 3 share the bodies at 0x007268B0, 0x007267D0 and 0x007B51E0.
    virtual void MoveNext()
    {
        ++index;
    }
    virtual bool IsValid()
    {
        return index >= 0 && index < static_cast<int>(arr->size());
    }
    virtual unsigned int GetKey()
    {
        return index;
    }
    virtual SmartData::IAttribute *GetValue(); // override slot 4, matched, 0x00631A60
    virtual ~ObjectIDArrayIteratorImpl()
    {
    }
    ECBase::ECDynArray<unsigned int> *arr;
    int index;
};
