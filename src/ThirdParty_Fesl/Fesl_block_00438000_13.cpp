// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include <EASTL/allocator.h>
#include <string.h>
extern int DAT_00AE56C0;
extern int DAT_00AE5674;
struct FeslStringBlock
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
struct FeslHistoryHead;
struct Iterator
{
    FeslHistoryHead *node;
};
struct FeslHistoryHead
{
    Iterator next, prev;
    eastl::allocator stream;
    __forceinline Iterator begin() const
    {
        return next;
    }
    void FUN_00438560(FeslHistoryHead *, Iterator, FeslHistoryHead *, CopyTag);
};
struct FeslObject
{
    int *volatile vtable;
    FeslStringBlock a, b, c;
    int unk64, unk68, unk6c, unk70, unk74, unk78;
    int *volatile vtable2;
    FeslHistoryHead node;
};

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
    FeslHistoryHead *dst = &self->node;
    FeslHistoryHead *other = (FeslHistoryHead *)&src->node;
    memset(dst, 0, 8);
    dst->stream.eastl::allocator::allocator(other->stream);
    dst->next.node = dst;
    dst->prev.node = dst;
    dst->FUN_00438560(dst, other->begin(), other, CopyTag());
    return self;
}

int DAT_00AE56C0 = 4430128;
int DAT_00AE5674 = 4428416;
