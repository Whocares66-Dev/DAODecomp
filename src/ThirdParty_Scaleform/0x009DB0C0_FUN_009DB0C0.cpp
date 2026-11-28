struct RefCount;
struct RefThingCtor
{
    int tag;
    RefCount *value;
    int extra1, extra2;
    RefThingCtor *FUN_00982C00(RefCount *);
    void FUN_00983360();
};
void *__fastcall FUN_0097B210(void *);
typedef int(__thiscall *TypeFn)(void *);
typedef void *(__thiscall *GetFn)(void *);
typedef void(__thiscall *VisitFn)(void *, void *, RefThingCtor *, int);
struct Entry
{
    int key;
    void *value;
};
struct Collection
{
    Entry *entries;
    unsigned count;
};
__forceinline bool IsType(unsigned n)
{
    switch (n)
    {
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}
// Visits entries whose type is between 2 and 5 and whose associated value is
// present.
// FUNCTION: 0x009DB0C0
void __fastcall FUN_009DB0C0(Collection *self, void *, void *visitor, int unused)
{
    for (unsigned i = 0; i < self->count; ++i)
    {
        void *item = self->entries[i].value;

        if (IsType(((TypeFn)(*(void ***)item)[37])(item)) &&
            *(int *)((char *)*(void **)((GetFn)(*(void ***)item)[2])(item) + 0x14))
        {
            RefThingCtor temp;
            void **visitorVt = *(void ***)visitor + 1;
            ((VisitFn)*visitorVt)(visitor, ((GetFn)(*(void ***)item)[2])(item),
                                  temp.FUN_00982C00((RefCount *)FUN_0097B210(item)), 0);
            if ((unsigned char)temp.tag >= 5)
                temp.FUN_00983360();
        }
    }
}
