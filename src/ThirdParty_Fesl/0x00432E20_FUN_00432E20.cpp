#include <stddef.h>
#include <new>
extern void *FUN_0041E210(size_t);
struct FeslObject
{
    int unk00;
    FeslObject *unk04;
    void FUN_0042EFB0(int, void *);
    FeslObject(FeslObject *) throw();
};
extern int DAT_00AE1A8C, DAT_00AE4F50, DAT_00AE4C38, DAT_00AE4C90, DAT_00AE4CE8, DAT_00AE50B8, DAT_00AE5110,
    DAT_00AE4D98, DAT_00AE4D40, DAT_00AE5178, DAT_00AE51D0, DAT_00AE4DF0, DAT_00AE4E48, DAT_00AE4EA0, DAT_00AE4EF8,
    DAT_00AE4F58, DAT_00AE4FB0, DAT_00AE5008, DAT_00AE5060, DAT_00AE5280;
struct FeslEntry
{
    int *table;
    FeslObject *owner;
    int id, zero;
    int rest[300];
    FeslEntry(FeslObject *o, int *t) throw() : owner(o), id(-1), zero(0)
    {
        table = t;
    }
};
// Registers the available FESL objects with their owner.
// FUNCTION: 0x00432E20
void __fastcall FUN_00432E20(FeslObject *self)
{
    FeslObject *owner = self->unk04;
    FeslEntry *p;
    void *memory;
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4C38);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(0, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4C90);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(1, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4CE8);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(2, p);
    memory = FUN_0041E210(0x14);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE50B8);
        ((char *)p)[0x10] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(3, p);
    memory = FUN_0041E210(0x14);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5110);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(4, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4D98);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(6, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4D40);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(5, p);
    memory = FUN_0041E210(0x4C0);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5178);
        p->rest[0] = 2;
        ((char *)p)[0x14] = 0;
        ((char *)p)[0x94] = 0;
        ((char *)p)[0xB4] = 0;
        ((char *)p)[0x4B4] = 0;
        *(int *)((char *)p + 0x4B8) = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(7, p);
    memory = FUN_0041E210(0x4BC);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE51D0);
        p->rest[0] = 3;
        p->rest[1] = 2;
        ((char *)p)[0x18] = 0;
        ((char *)p)[0x98] = 0;
        ((char *)p)[0xB8] = 0;
        ((char *)p)[0x4B8] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(8, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4DF0);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(9, p);
    memory = FUN_0041E210(0x4CC);
    p = (FeslEntry *)memory;
    if (p)
        p = (FeslEntry *)new (memory) FeslObject(owner);
    else
        p = 0;
    owner->FUN_0042EFB0(10, p);
    memory = FUN_0041E210(0x20);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4E48);
        p->rest[0] = 0;
        p->rest[1] = 0;
        ((char *)p)[0x18] = 0;
        ((char *)p)[0x19] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x1A] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(11, p);
    memory = FUN_0041E210(0x60);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4EA0);
        p->rest[0] = 0;
        p->rest[1] = 0;
        p->rest[2] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x20] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(12, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4EF8);
        p->rest[0] = 0;
        p->rest[1] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(13, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p->owner = owner;
        p->id = -1;
        p->zero = 0;
        *(volatile int *)&p->rest[0] = (int)&DAT_00AE1A8C;
        p->table = &DAT_00AE4F58;
        p->rest[0] = (int)&DAT_00AE4F50;
        ((char *)p)[0x14] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(14, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4FB0);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(15, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5008);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(17, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5060);
        p->rest[0] = 0;
        ((char *)p)[0x14] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(16, p);
    memory = FUN_0041E210(0x28);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5280);
        p->rest[0] = 0;
        p->rest[1] = 0;
        p->rest[2] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x20] = 0;
        ((volatile char *)p)[0x24] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(18, p);
}
