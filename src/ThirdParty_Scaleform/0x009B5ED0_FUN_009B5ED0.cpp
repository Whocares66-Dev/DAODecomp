namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
struct ScaleformThing
{
    int data[4];
    ScaleformThing(const ScaleformThing &) throw();
    static void *operator new(unsigned int n)
    {
        return GMemory::Alloc(n);
    }
};
struct Owner
{
    int pad0[13];
    ScaleformThing **items;
    unsigned int count;
    __forceinline ScaleformThing *&At(unsigned int i)
    {
        return items[i];
    }
    void FUN_009B5ED0();
};
// Copies each non-null item into a newly allocated object.
// FUNCTION: 0x009B5ED0
void Owner::FUN_009B5ED0()
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (At(i))
            At(i) = new ScaleformThing(*At(i));
    }
}
