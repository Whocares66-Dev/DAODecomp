struct Owner;
struct FeslBuf
{
    void Reset();
};
struct FeslObject
{
    int pad[6];
    int unk18;
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, int);
    void FUN_0042CE70(FeslObject *, Owner *, unsigned);
    void FUN_00428530(FeslObject *, const char **, unsigned);
    void FUN_0042D2A0(FeslObject *, Owner *, unsigned, const char **, unsigned, unsigned);
};
extern const char *DAT_00BF1AD8;
int FUN_0041E160(unsigned);
// Resets a message and populates its transaction, owners, period, and values.
// From src/ThirdParty_Fesl/0x0042D2A0_FUN_0042D2A0.cpp
// FUNCTION: 0x0042D2A0
void FeslObject::FUN_0042D2A0(FeslObject *msg, Owner *owners, unsigned count, const char **values, unsigned n,
                              unsigned period)
{
    const char *txn = DAT_00BF1AD8;
    ((FeslBuf *)msg)->Reset();
    msg->unk18 = 0x72616e6b;
    msg->FUN_00424690("TXN", txn);
    FUN_0042CE70(msg, owners, count);
    msg->FUN_00424580("periodId", FUN_0041E160(period));
    FUN_00428530(msg, values, n);
}

#include <intrin.h>
struct FeslContext
{
    void FUN_0042E390(int);
};
struct Service
{
    virtual FeslContext *Get();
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
    virtual Service *Get();
};
extern Manager *DAT_00C1D9E4;
void __stdcall FUN_0041CEC0(void *, int);
namespace Fesl
{
class FeslDate
{
  public:
    virtual ~FeslDate() throw()
    {
    }
    int data[2];
};
} // namespace Fesl
struct Leaf
{
    int data[4];
    Fesl::FeslDate a, b;
    char pad[0x58];
};
struct FeslU05Link
{
    FeslU05Link *next;
    FeslU05Link *prev;
};
struct LeafNode : FeslU05Link
{
    Leaf value;
};
extern const int PTR_FUN_00AE5664, PTR_FUN_00AE5684;
template <const int &V> struct ReceiverForVtable;
template <> struct ReceiverForVtable<PTR_FUN_00AE5664>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
        FeslU05Link *p = head.next;
        while (p != &head)
        {
            LeafNode *n = (LeafNode *)p;
            p = p->next;
            n->value.b.Fesl::FeslDate::~FeslDate();
            _ReadWriteBarrier();
            n->value.a.Fesl::FeslDate::~FeslDate();
            typedef void(__thiscall * D)(void *, void *, int);
            ((D)FUN_0041CEC0)(&allocator, n, 0x78);
        }
    }
    FeslU05Link head;
    int allocator;
};
namespace Fesl
{
class FeslU05FeslDateTime
{
  public:
    FeslU05FeslDateTime(const FeslU05FeslDateTime &) throw();
    int data[30];
};
} // namespace Fesl
template <> struct ReceiverForVtable<PTR_FUN_00AE5684>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
        Service *s = DAT_00C1D9E4->Get();
        if (s && s->Get())
        {
            Service *t = DAT_00C1D9E4->Get();
            FeslContext *c = t ? t->Get() : 0;
            c->FUN_0042E390((int)this);
        }
    }
    char data[0x60];
    ReceiverForVtable<PTR_FUN_00AE5664> list;
};
struct Rec
{
    Rec *operator=(const Rec &);
};
struct FeslU05Node
{
    FeslU05Node *next;
    FeslU05Node *prev;
    Fesl::FeslU05FeslDateTime value;
};
// Sorts a linked range of records with a supplied comparison.
// From src/ThirdParty_Fesl/0x0043A630_FUN_0043A630.cpp
// FUNCTION: 0x0043A630
void FUN_0043A630(FeslU05Node *first, FeslU05Node *last,
                  bool(__cdecl *compare)(Fesl::FeslU05FeslDateTime, Fesl::FeslU05FeslDateTime))
{
    if (first != last)
        for (FeslU05Node *i = first->next; i != last; i = i->next)
        {
            Fesl::FeslU05FeslDateTime value(i->value);
            FeslU05Node *previous = i->prev;
            FeslU05Node *current = i;
            while (current != first)
            {
                if (!compare(value, previous->value))
                    break;
                *(Rec *)&current->value = *(Rec *)&previous->value;
                current = current->prev;
                previous = previous->prev;
            }
            *(Rec *)&current->value = *(Rec *)&value;
            ((ReceiverForVtable<PTR_FUN_00AE5684> *)&value)->ReceiverForVtable<PTR_FUN_00AE5684>::~ReceiverForVtable();
        }
}
