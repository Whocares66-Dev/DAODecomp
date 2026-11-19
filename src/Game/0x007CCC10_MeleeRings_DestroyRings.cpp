// Candidate for 0x007CCC10 MeleeRings::DestroyRings. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MeleeRings {
public:
    void Clear(bool freeStorage);
    void DestroyRings();
};

// FUNCTION: 0x007CCC10
void MeleeRings::DestroyRings()
{
    Clear(true);
}
