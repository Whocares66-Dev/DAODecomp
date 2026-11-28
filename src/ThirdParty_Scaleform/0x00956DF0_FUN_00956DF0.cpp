namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    void FUN_00956050();
} Item;
typedef struct
{
    char pad[0xaa4];
    Item **items;
    unsigned count;
    unsigned flags;
} Data;
// Destroys the entries and releases their storage when permitted.
// FUNCTION: 0x00956DF0
void __fastcall FUN_00956DF0(Data *self)
{
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i)
    {
        Item *p = self->items[i];
        if (p)
        {
            p->FUN_00956050();
            GMemory::Free(p);
        }
    }
    unsigned flags = self->flags;
    self->count = 0;
    unsigned mode = flags >> 30;
    if (mode == 0 || ((((unsigned char)(mode >> 1) & 1) == 0 || (flags & 0x3fffffff) <= 0) && ((mode & 1) == 0)))
    {
        self->flags = flags & 0xc0000000;
        if (self->items)
            GMemory::Free(self->items);
        self->items = 0;
    }
}
