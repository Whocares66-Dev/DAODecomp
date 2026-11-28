// Initializes eight words by repeatedly applying a xorshift transform.
static struct
{
    unsigned state[8];
    // FUNCTION: 0x009B39E0
    __declspec(noinline) void FUN_009B39E0(unsigned input)
    {
        unsigned seed = input;
        for (int i = 0; i < 8; ++i)
        {
            seed ^= seed << 13;
            seed ^= seed >> 17;
            seed ^= seed << 5;
            state[i] = seed;
        }
    }
} instance;

void use(unsigned s)
{
    instance.FUN_009B39E0(s);
}
