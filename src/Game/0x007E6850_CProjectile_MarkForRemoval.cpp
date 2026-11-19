// Candidate for 0x007E6850 CProjectile::MarkForRemoval. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct CProjectile {
    int pad0[0x444 / 4];
    int life;
    void MarkForRemoval();
};

// FUNCTION: 0x007E6850
void CProjectile::MarkForRemoval()
{
    life = 2;
}
