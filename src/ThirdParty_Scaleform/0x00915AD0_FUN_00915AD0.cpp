// Candidate for 0x00915AD0 FUN_00915AD0. Check: python tools/daocheck.py <this file>
// Returns slot[mode] for mode 1 or 2, else 0. Stand-in class: the packet names no class.

struct StandIn
{
    int pad0[6];      // +0x00
    int slots[3];     // +0x18
    int mode;         // +0x24
    int Lookup() const;
};

// FUNCTION: 0x00915AD0
int StandIn::Lookup() const
{
    int m = mode;
    if ((unsigned)(m - 1) < 2u)
        return slots[m];
    return 0;
}
