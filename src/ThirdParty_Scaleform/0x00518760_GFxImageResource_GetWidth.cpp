namespace EC {
class ChunkManager {
public:
    virtual void vf00();
    virtual unsigned int GetWidth();
};
}

class CCArea {
public:
    int pad0[0xc / 4];
    EC::ChunkManager* chunkManager;
    unsigned int GetWidth();
};

// FUNCTION: 0x00518760
unsigned int CCArea::GetWidth()
{
    EC::ChunkManager* cm = chunkManager;
    if (cm != 0)
        return cm->GetWidth();
    return 0;
}
