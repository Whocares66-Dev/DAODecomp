// Candidate for 0x007CCC00 MeleeRings::MeleeRings. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MeleeRing;

namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
};
}

class MeleeRings {
public:
    MeleeRings();
    std::vector<MeleeRing*> rings;
};

// FUNCTION: 0x007CCC00
MeleeRings::MeleeRings() : rings(0)
{
}
