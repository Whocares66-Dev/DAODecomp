namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct Input
{
    FUN_0097B320_t *FUN_0097DC20();
};
struct Object
{
    char pad[0xacc];
    FUN_0097B320_t *ptr;
    void FUN_00950D30(Input *);
};
// Replaces the retained object obtained from the input.
// FUNCTION: 0x00950D30
void Object::FUN_00950D30(Input *input)
{
    if (!input)
    {
        FUN_0097B320_t *old = ptr;
        if (old && --old->refs <= 0)
        {
            old->ReleasePair();
            GMemory::Free(old);
        }
        ptr = 0;
        return;
    }
    FUN_0097B320_t *value = input->FUN_0097DC20();
    if (value)
        ++value->refs;
    FUN_0097B320_t *old = ptr;
    if (old && --old->refs <= 0)
    {
        old->ReleasePair();
        GMemory::Free(old);
    }
    ptr = value;
}
