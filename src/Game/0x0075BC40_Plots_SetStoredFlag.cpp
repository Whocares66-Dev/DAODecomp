// Candidate for 0x0075BC40 Plots::SetStoredFlag.

class Plots
{
public:
    static void __stdcall SetStoredFlag(unsigned int *words, unsigned int flag, bool value);
};

// FUNCTION: 0x0075BC40
void __stdcall Plots::SetStoredFlag(unsigned int *words, unsigned int flag, bool value)
{
    unsigned int idx = flag >> 5;
    unsigned int bit = 1u << (flag & 0x1f);
    if (value)
        words[idx] |= bit;
    else
        words[idx] &= ~bit;
}
