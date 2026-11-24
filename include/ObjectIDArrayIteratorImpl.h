#pragma once
#include "ECBase/ECDynArray.h"

#include <xutility>


namespace SmartData {
class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl();
    virtual void MoveNext() = 0;
    virtual bool IsValid() = 0;
    virtual unsigned int GetKey() = 0;
    virtual void* GetValue() = 0;
};
}

class ObjectIDArrayIteratorImpl : public SmartData::MemberIteratorImpl {
public:
    ObjectIDArrayIteratorImpl();
    virtual void MoveNext();  /* override slot 1, not yet matched, named after SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::MoveNext */
    virtual bool IsValid();  // override slot 2, matched, 0x007267D0
    virtual unsigned int GetKey();  /* override slot 3, not yet matched, named after SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::GetKey */
    virtual void* GetValue();  // override slot 4, matched, 0x00631A60
    virtual ~ObjectIDArrayIteratorImpl();
    ECBase::ECDynArray<unsigned int>* arr;
    unsigned int index;
};


