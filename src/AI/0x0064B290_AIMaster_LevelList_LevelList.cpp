// Candidate for 0x0064B290 AIMaster::LevelList::LevelList. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    vector(unsigned int count);
    int pad[4];
};
}

namespace AIMaster {
class LevelList {
public:
    LevelList();
    std::vector<unsigned int> objectIds;
    int cursor;
};
}

// FUNCTION: 0x0064B290
AIMaster::LevelList::LevelList() : objectIds(0), cursor(0) {}
