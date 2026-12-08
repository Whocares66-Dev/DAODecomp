#pragma once

namespace SmartData
{
class IAttribute;
// The base of the engine's member iterators (ArrayMemberIteratorImpl,
// PointerArrayMemberIteratorImpl, MapMemberIteratorImpl,
// ObjectIDArrayIteratorImpl; RTTI shows one nonvirtual base at offset 0). The
// vftable slots are: 0 destructor, 1 advance, 2 validity, 3 key, 4 value.
class MemberIteratorImpl
{
  public:
    virtual ~MemberIteratorImpl()
    {
    }
    virtual void MoveNext() = 0;
    virtual bool IsValid() = 0;
    virtual unsigned int GetKey() = 0;
    virtual IAttribute *GetValue() = 0;
};
} // namespace SmartData
