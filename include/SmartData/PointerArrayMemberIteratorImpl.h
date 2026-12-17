#pragma once
#include "SmartData/MemberIteratorImpl.h"

namespace SmartData
{
template <class T> class PointerArrayMemberIteratorImpl : public MemberIteratorImpl
{
  public:
    explicit PointerArrayMemberIteratorImpl(T *v) : view(v), index(0)
    {
    }
    virtual void MoveNext()
    {
        ++index;
    }
    virtual bool IsValid();
    virtual unsigned int GetKey()
    {
        return index;
    }
    virtual IAttribute *GetValue();
    T *view;   // +4
    int index; // +8
};
} // namespace SmartData
