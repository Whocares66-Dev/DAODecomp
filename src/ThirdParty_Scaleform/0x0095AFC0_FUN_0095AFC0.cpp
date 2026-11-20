// Candidate for 0x0095AFC0 FUN_0095AFC0. Check: python tools/daocheck.py <this file>

class GFxMovieRoot {
public:
    char pad0[0x9b8];
    unsigned int field_0x9B8;
    void vfunction49(unsigned int v);
};

// FUNCTION: 0x0095AFC0
void GFxMovieRoot::vfunction49(unsigned int v)
{
    if (v > 4) {
        v = 4;
    }
    field_0x9B8 = v;
}
