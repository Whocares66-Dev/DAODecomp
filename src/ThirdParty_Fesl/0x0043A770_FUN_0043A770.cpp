struct FeslContext
{
    void FUN_0042E390(int);
};
struct ContextHolder
{
    virtual FeslContext *get();
};
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual ContextHolder *get();
};
extern Manager *DAT_00C1D9E4;

namespace Fesl
{
struct FeslDate
{
    virtual __forceinline ~FeslDate() throw()
    {
    }
};
} // namespace Fesl

struct Node
{
    Node *next;
    Node *prev;
};

struct DateNode : Node
{
    int unk08[4];
    Fesl::FeslDate date;
};

struct Allocator
{
    void FUN_0041CEC0(void *allocation, int size) throw();
    int unk0[2];
};

extern int DAT_00AE56C0;
extern int DAT_00AE5674;

struct FeslObject
{
    int *unk0;
    int unk04[30];
    int *unk7C;
    Node sentinel;
    Allocator allocator;

    FeslObject(const FeslObject &) throw();
    FeslObject &FUN_00439EF0(const FeslObject &);

    __forceinline void cleanup()
    {
        unk0 = &DAT_00AE56C0;
        ContextHolder *holder = DAT_00C1D9E4->get();
        if (holder && holder->get())
        {
            holder = DAT_00C1D9E4->get();
            (holder ? holder->get() : 0)->FUN_0042E390((int)this);
        }

        unk7C = &DAT_00AE5674;
        Node *node = sentinel.next;
        while (node != &sentinel)
        {
            DateNode *old = static_cast<DateNode *>(node);
            node = node->next;
            old->date.FeslDate::~FeslDate();
            allocator.FUN_0041CEC0(old, 0x68);
        }
    }
};

struct ListNode
{
    ListNode *next;
    ListNode *prev;
    FeslObject value;
};

typedef bool(__cdecl *Compare)(FeslObject, FeslObject);

// Insertion-sorts the records between first and last using the supplied
// comparison.
// FUNCTION: 0x0043A770
void FUN_0043A770(ListNode *first, ListNode *last, Compare compare)
{
    if (first != last)
    {
        for (ListNode *current = first->next; current != last; current = current->next)
        {
            FeslObject value(current->value);
            ListNode *pos = current;
            ListNode *previous = current->prev;
            while (pos != first && compare(value, previous->value))
            {
                pos->value.FUN_00439EF0(previous->value);
                pos = pos->prev;
                previous = previous->prev;
            }
            pos->value.FUN_00439EF0(value);
            value.cleanup();
        }
    }
}
