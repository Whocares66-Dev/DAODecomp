class ChunkManager {
public:
    virtual ~ChunkManager();
    virtual void vf04();
    virtual int RoomAt(void* scene, void* point);
};

class CCArea {
public:
    int pad0[0x62C / 4];
    void* scene;
    int pad1[(0x658 - 0x630) / 4];
    ChunkManager* chunkManager;
    int RoomAt(void* point);
};

// FUNCTION: 0x0067B3A0
int CCArea::RoomAt(void* point)
{
    ChunkManager* cm = chunkManager;
    if (cm != 0) {
        return cm->RoomAt(scene, point);
    }
    return 0;
}
