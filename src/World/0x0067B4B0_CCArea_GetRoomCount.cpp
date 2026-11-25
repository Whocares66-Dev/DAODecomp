namespace EC {
class ChunkManager {
public:
    virtual void vf00();
    virtual unsigned int GetRoomCount();
};
}

#include "CCArea.h"


// FUNCTION: 0x0067B4B0
unsigned int CCArea::GetRoomCount()
{
    EC::ChunkManager* cm = chunkManager_658;
    if (cm != 0)
        return cm->GetRoomCount();
    return 0;
}
