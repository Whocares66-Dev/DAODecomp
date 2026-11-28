struct Pair
{
    unsigned a, b;
};
struct Node
{
    Node *next;
    int pad[3];
    unsigned key;
    unsigned value;
};
struct Tree
{
    int pad0;
    int head[4];
    int count;
    Node *freeNodes;
    struct
    {
        void *FUN_0041CE80(unsigned, int);
        int unk0[3];
    } allocator;
    unsigned size;
};
void *__stdcall FUN_0041CE80(unsigned, int);
void __cdecl FUN_00421200(Node *, Node *, void *, int);

#include <string.h>

struct Links
{
    Links *next;
    Links *prev;
    __forceinline Links()
    {
        memset(this, 0, sizeof(*this));
    }
};

struct FeslAllocator
{
    void FUN_0041CE70(const FeslAllocator *) throw();
    __forceinline FeslAllocator(const FeslAllocator &src)
    {
        FUN_0041CE70(&src);
    }
};

struct CopyTag
{
    unsigned char value;
};
struct Iterator
{
    Links *node;
};

__forceinline Iterator iterator(Links *p)
{
    Iterator it = {p};
    return it;
}

struct List
{
    Links head;
    FeslAllocator allocator;

    void FUN_00438740(Iterator position, Iterator first, Iterator last, CopyTag) throw();
    __forceinline List(const List &other) throw() : allocator(other.allocator)
    {
        head.next = &head;
        head.prev = &head;
        FUN_00438740(iterator(&head), iterator(other.head.next), iterator(const_cast<Links *>(&other.head)), CopyTag());
    }
};

namespace Fesl
{
class FeslDate
{
  public:
    virtual ~FeslDate() throw()
    {
    }
    unsigned char month, day;
    unsigned short year;
};

class FeslDateTime : public FeslDate
{
  public:
    unsigned char hour, minute, second;
};
} // namespace Fesl

// The two unnamed polymorphic types are identified by their vftables.
extern const int PTR_FUN_00AE5664, PTR_FUN_00AE5684;
template <const int &Table> struct ReceiverForVtable;

template <> struct ReceiverForVtable<PTR_FUN_00AE5664>
{
    virtual ~ReceiverForVtable();
    List entries;
    __forceinline ReceiverForVtable(const ReceiverForVtable &other) throw() : entries(other.entries)
    {
    }
};

struct Text32
{
    char text[32];
};
template <> struct ReceiverForVtable<PTR_FUN_00AE5684>
{
    virtual ~ReceiverForVtable();
    Text32 group, name;
    int count;
    int unk48, unk4C, unk50, unk54;
    Fesl::FeslDateTime date;
    ReceiverForVtable<PTR_FUN_00AE5664> list;

    ReceiverForVtable(const ReceiverForVtable &other);
};

typedef ReceiverForVtable<PTR_FUN_00AE5684> Record;

struct FeslObject
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslEntry
{
    char pad[0x68];
};
struct FeslGroup
{
    FeslEntry *FUN_00439AD0(char *);
};
struct FeslManager
{
    FeslGroup *FUN_00439C00(char *);
};
struct FeslRoot
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual FeslManager *f15();
};
extern FeslRoot *DAT_00C1D9E4;
extern FeslObject *FUN_0041E260();
bool __fastcall FUN_00436F30(char *);

// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520
void __fastcall FUN_00439520(Tree *self, void *, Node **out, Node *parent, unsigned *value, char flag)
{
    int side = !flag && parent != (Node *)&self->head && value[0] >= parent->key;
    Node *node = self->freeNodes;
    if (node)
        self->freeNodes = node->next;
    else
        node = (Node *)self->allocator.FUN_0041CE80(self->size, 0);
    if (&node->key)
        *(struct Pair *)&node->key = *(struct Pair *)value;
    FUN_00421200(node, parent, &self->head, side);
    Node **dest = (Node * *volatile &)out;
    ++self->count;
    *dest = node;
}

// From src/ThirdParty_Fesl/0x00439DA0_FUN_00439DA0.cpp
// Copies the achievement record, including its timestamp and linked entries.
// FUNCTION: 0x00439DA0
Record::ReceiverForVtable(const Record &other)
    : group(other.group), name(other.name), count(other.count), unk48(other.unk48), unk4C(other.unk4C),
      unk50(other.unk50), unk54(other.unk54), date(other.date), list(other.list)
{
}

// From src/ThirdParty_Fesl/0x0043A140_FUN_0043A140.cpp
// Resolves a stored entry when the current state permits it.
// FUNCTION: 0x0043A140
char *__fastcall FUN_0043A140(char *self)
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4)
        goto valid;
fail:
    return 0;
valid:
    if (FUN_00436F30(self))
    {
        FeslManager *manager = DAT_00C1D9E4->f15();
        FeslGroup *group = manager->FUN_00439C00(self + 4);
        if (!group)
            return 0;
        FeslEntry *entry = group->FUN_00439AD0(self + 0x24);
        if (!entry)
            return 0;
        return (char *)entry + 0x68;
    }
    return self + 0x58;
}
