namespace Core {
struct PointerArray {
    int unk0;
    int unk4;
    void DeleteAllRaw();
    void Free();
};
}

namespace std {
template<class T>
struct list {
    int unk[4];
    void _Tidy() throw();
    ~list() throw();
};
}

class MeleeRing {
public:
    int pad0[0xC];
    std::list<unsigned int> claimants;
    Core::PointerArray corners;
    Core::PointerArray places;
    ~MeleeRing() throw();
};

// FUNCTION: 0x007CBFC0
MeleeRing::~MeleeRing() throw()
{
    corners.DeleteAllRaw();
    places.DeleteAllRaw();
    places.Free();
    corners.Free();
}
