struct Pair
{
    unsigned *p;
    unsigned extra;
};
static struct
{
    void FUN_0097A6E0(Pair *value, unsigned hash);
    // Passes a pointer and associated value with a hash of the pointed-to data.
    // FUNCTION: 0x0097A8A0
    __declspec(noinline) void FUN_0097A8A0(unsigned *p, unsigned extra)
    {
        Pair value = {p, extra};
        FUN_0097A6E0(&value, (*p >> 6) ^ p[2] ^ *p);
    }
} instance;
void use()
{
    instance.FUN_0097A8A0(0, 0);
}
