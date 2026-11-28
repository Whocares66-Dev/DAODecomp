struct Iterator
{
    int *p;
    Iterator(int *q) : p(q)
    {
    }
    Iterator(const Iterator &q) : p(q.p)
    {
    }
};
void FUN_004395E0();
void FUN_0043A770(Iterator, Iterator, void (*)());
extern void (*DAT_00BF1E08)();
void FUN_004373A0();
static struct
{
    int pad;
    int unk4;
    // Sorts the entries using the supplied comparator and resets the callback.
    // FUNCTION: 0x0043AF10
    void FUN_0043AF10(void *p)
    {
        if (p)
            DAT_00BF1E08 = (void (*)())p;
        FUN_0043A770(Iterator((int *)unk4), Iterator(&unk4), FUN_004395E0);
        DAT_00BF1E08 = FUN_004373A0;
    }
} object;
void force_emit(void *p)
{
    object.FUN_0043AF10(p);
}
