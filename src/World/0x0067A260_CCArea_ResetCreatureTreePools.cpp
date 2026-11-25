// Candidate for 0x0067A260 CCArea::ResetCreatureTreePools. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCArea.h"


// FUNCTION: 0x0067A260
void CCArea::ResetCreatureTreePools()
{
    treeNodesUsed[0] = 0;
    treeNodesUsed[1] = 0;
}
