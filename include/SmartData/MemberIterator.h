#pragma once
namespace SmartData
{
struct MemberIteratorNode
{
    virtual ~MemberIteratorNode();
    virtual void Advance();
    virtual bool Slot2();
    virtual unsigned int GetKey();
    virtual void *GetValue();
    virtual void Slot5();
    virtual void Slot6();
    virtual void *GetNameForKey(unsigned int key);
};
class MemberIterator
{
  public:
    virtual ~MemberIterator();
    MemberIterator(void *owner);
    void MoveNext();
    bool IsValid();
    unsigned int GetKey();
    void *GetValue();
    void *GetName();
    void *owner;
    MemberIteratorNode *current;
};
} // namespace SmartData
