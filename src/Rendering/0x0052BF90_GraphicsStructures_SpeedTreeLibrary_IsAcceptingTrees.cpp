// Candidate for 0x0052BF90 GraphicsStructures::SpeedTreeLibrary::IsAcceptingTrees. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeLibrary {
public:
    int pad0[0x214 / 4];
    unsigned char flags : 1;
    unsigned char rest : 7;
    int pad1[(0x218 - 0x215) / 4 + 1];
    bool IsAcceptingTrees() const;
};
}

// FUNCTION: 0x0052BF90
bool GraphicsStructures::SpeedTreeLibrary::IsAcceptingTrees() const {
    return flags;
}
