// Candidate for 0x009E40D0 FUN_009E40D0. Check: python tools/daocheck.py <this file>

struct Pt { float x; float y; };

// Stand-in: only the paged point table at +0x128 is used. Stand-in name, no evidence for it.
class PagedPointTable {
public:
    int pad0[0x128 / 4];
    Pt** pages;   // +0x128: pages[handle >> 10] is a page of Pt, indexed by handle & 0x3ff
    float FUN_009E40D0(unsigned p1, unsigned p2, unsigned p3);
};

// Z component of the cross product of the edges p1->p2 and p2->p3 (points looked up by handle).
// FUNCTION: 0x009E40D0
float PagedPointTable::FUN_009E40D0(unsigned p1, unsigned p2, unsigned p3)
{
    p3 &= 0xbfffffff; p2 &= 0xbfffffff; p1 &= 0xbfffffff;
    Pt* a = pages[p3 >> 10] + (p3 & 0x3ff);
    Pt* b = pages[p2 >> 10] + (p2 & 0x3ff);
    Pt* c = pages[p1 >> 10] + (p1 & 0x3ff);
    return (a->x - b->x) * (b->y - c->y) - (b->x - c->x) * (a->y - b->y);
}


