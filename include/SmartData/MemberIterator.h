#pragma once
namespace SmartData
{
struct MemberIteratorNode
{
    virtual ~MemberIteratorNode();
    virtual void Advance();
    virtual bool Slot2();
    virtual unsigned int unk0C();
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
    union {
        void *owner;
        MemberIteratorNode *unk4;
    };
    union {
        MemberIteratorNode *current;
        MemberIteratorNode *target;
        MemberIteratorNode *unk8;
    };
};
} // namespace SmartData
