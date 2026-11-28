#include <string.h>
namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const MemoryReadStream &);
};
} // namespace Physics
extern int DAT_00AE56C0;
extern int DAT_00AE5674;
struct Block
{
    int data[8];
};
struct CopyTag
{
    char value;
    CopyTag() : value(0)
    {
    }
};
struct Node;
struct Iterator
{
    Node *node;
};
struct Node
{
    Iterator next, prev;
    Physics::MemoryReadStream stream;
    __forceinline Iterator begin() const
    {
        return next;
    }
    void FUN_00438560(Node *, Iterator, Node *, CopyTag);
};
struct FeslObject
{
    int *volatile vtable;
    Block a, b, c;
    int unk64, unk68, unk6c, unk70, unk74, unk78;
    int *volatile vtable2;
    Node node;
};

struct Entry
{
    char data[0x88];
};
struct Result
{
    char pad[0x40];
    Entry *first;
    Entry *last;
};
struct Lookup
{
    Result *FUN_00439C00(void *);
};
struct Service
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
    virtual Lookup *f3c();
};
extern Service *DAT_00C1D9E4;

// From src/ThirdParty_Fesl/0x00439480_FUN_00439480.cpp
// Copies the object fields and initializes its linked list from the source.
// FUNCTION: 0x00439480
FeslObject *__fastcall FUN_00439480(FeslObject *self, void *, const FeslObject *src)
{
    self->vtable = &DAT_00AE56C0;
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    self->unk68 = src->unk68;
    self->unk6c = src->unk6c;
    self->unk70 = src->unk70;
    self->unk74 = src->unk74;
    self->unk78 = src->unk78;
    self->vtable2 = &DAT_00AE5674;
    Node *dst = &self->node;
    Node *other = (Node *)&src->node;
    memset(dst, 0, 8);
    dst->stream.vfunction8(other->stream);
    dst->next.node = dst;
    dst->prev.node = dst;
    dst->FUN_00438560(dst, other->begin(), other, CopyTag());
    return self;
}

// From src/ThirdParty_Fesl/0x0043A1C0_FUN_0043A1C0.cpp
// Looks up the object key and counts its entries.
// FUNCTION: 0x0043A1C0
int __fastcall FUN_0043A1C0(char *object)
{
    Lookup *lookup = DAT_00C1D9E4->f3c();
    Result *result = lookup->FUN_00439C00(object + 4);
    if (result)
        return result->last - result->first;
    return 0;
}
