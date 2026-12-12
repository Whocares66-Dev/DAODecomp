#pragma once
#include "SmartData/MemberIteratorImpl.h"
namespace ECBase
{
class ECString;
}
namespace SmartData
{
class IAttribute;
class MemberIterator
{
  public:
    virtual ~MemberIterator();
    MemberIterator(IAttribute *owner);
    void MoveNext();
    bool IsValid();
    unsigned int GetKey();
    IAttribute *GetValue();
    ECBase::ECString *GetName();
    IAttribute *owner;
    MemberIteratorImpl *current;
};
} // namespace SmartData
