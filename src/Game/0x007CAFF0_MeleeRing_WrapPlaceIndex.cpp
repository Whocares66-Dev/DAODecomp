// Candidate for 0x007CAFF0 MeleeRing::WrapPlaceIndex.

namespace std {
template<class T> struct list {
    void* head;
    unsigned int size;
};
}

namespace Core {
struct PointerArray {
    unsigned int count;
    int pad0[4];
};
}

class MeleeRing {
public:
    int pad0[0xC];
    std::list<unsigned int> claimants;
    Core::PointerArray corners;
    Core::PointerArray places;
    unsigned int WrapPlaceIndex(int index);
    ~MeleeRing() throw();
};

// FUNCTION: 0x007CAFF0
unsigned int MeleeRing::WrapPlaceIndex(int index)
{
    unsigned int count = places.count;
    if (index < 0)
        return index + count;
    if (index > (int)(count - 1))
        index = index % (int)count;
    return index;
}
