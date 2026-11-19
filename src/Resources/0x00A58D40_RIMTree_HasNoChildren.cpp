// Candidate for 0x00A58D40 RIMTree::HasNoChildren. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class RIMTree {
public:
    int pad0[9];          // +0x00..+0x23
    volatile int mapSize; // +0x24: children.map.size
    bool HasNoChildren() const;
};

// FUNCTION: 0x00A58D40
bool RIMTree::HasNoChildren() const {
    int n = mapSize;
    return n == 0;
}
