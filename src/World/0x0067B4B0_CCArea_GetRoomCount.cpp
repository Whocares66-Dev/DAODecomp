namespace EC {
class ChunkManager {
public:
    virtual void vf00();
    virtual unsigned int GetRoomCount();
};
}

class CCArea {
public:
    int pad0[0x658 / 4];
    EC::ChunkManager* chunkManager;
    unsigned int GetRoomCount();
};

// FUNCTION: 0x0067B4B0
unsigned int CCArea::GetRoomCount()
{
    EC::ChunkManager* cm = chunkManager;
    if (cm != 0)
        return cm->GetRoomCount();
    return 0;
}
