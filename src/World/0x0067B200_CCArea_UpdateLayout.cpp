// Candidate for 0x0067B200 CCArea::UpdateLayout. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ChunkManager {
public:
    void Update();
};
}

#include "CCArea.h"


// FUNCTION: 0x0067B200
void CCArea::UpdateLayout()
{
    chunkManager_658->Update();
}
