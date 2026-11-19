// Candidate for 0x0075BC70 Plots::GetStoredFlag. Check: python tools/daocheck.py <this file>

class Plots
{
public:
    static bool __stdcall GetStoredFlag(const unsigned int *words, unsigned int flag);
};

// FUNCTION: 0x0075BC70
bool __stdcall Plots::GetStoredFlag(const unsigned int *words, unsigned int flag)
{
    if ((flag >> 5) > 3)
    {
        return false;
    }
    return (1u << (flag & 0x1f) & words[flag >> 5]) != 0;
}
