#pragma once
namespace SmartData { class IAttribute; }
namespace SmartData
{
struct MemberIteratorNode
{
    virtual ~MemberIteratorNode();
    virtual void Advance();
    virtual bool Slot2();
    virtual unsigned int GetKey();
    virtual SmartData::IAttribute *GetValue();
    virtual void Slot5();
    virtual void Slot6();
    virtual void *GetNameForKey(unsigned int key);
};
class MemberIterator
{
  public:
    virtual ~MemberIterator();
    MemberIterator(SmartData::IAttribute *owner);
    void MoveNext();
    bool IsValid();
    unsigned int GetKey();
    SmartData::IAttribute *GetValue();
    void *GetName();
    void *owner;
    MemberIteratorNode *current;
};
} // namespace SmartData
