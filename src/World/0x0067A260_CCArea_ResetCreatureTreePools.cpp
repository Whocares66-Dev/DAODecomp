// Candidate for 0x0067A260 CCArea::ResetCreatureTreePools. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCArea {
public:
    int pad0[0x5D8 / 4];
    unsigned int treeNodesUsed[2];
    void ResetCreatureTreePools();
};

// FUNCTION: 0x0067A260
void CCArea::ResetCreatureTreePools()
{
    treeNodesUsed[0] = 0;
    treeNodesUsed[1] = 0;
}
