namespace EC {
class ChunkManager {
public:
    int pad0[0x7c / 4];
    int layoutType;
};
}

#include "CCArea.h"


// FUNCTION: 0x0067B4D0
bool CCArea::IsChunkedLayout()
{
    if (chunkManager_658 != 0) {
        return chunkManager_658->layoutType == 1 ? true : false;
    }
    return false;
}
