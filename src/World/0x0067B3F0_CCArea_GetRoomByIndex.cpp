class ChunkManager {
public:
    virtual ~ChunkManager();
    virtual unsigned int GetRoomCount();
    virtual void vf08();
    virtual void* GetRoomAtIndex(int index);
};

class CCArea {
public:
    int pad0[0x658 / 4];
    ChunkManager* chunkManager;

    void* GetRoomByIndex(int index);
};

// FUNCTION: 0x0067B3F0
void* CCArea::GetRoomByIndex(int index)
{
    ChunkManager* cm = chunkManager;
    if (index >= 0 && cm != 0) {
        if (index < (int)cm->GetRoomCount()) {
            return cm->GetRoomAtIndex(index);
        }
    }
    return 0;
}
