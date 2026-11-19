// Candidate for 0x0067B430 CCArea::GetRoomById.

namespace EC {
class ChunkManager {
public:
    virtual ~ChunkManager();
    virtual int GetRoomCount();
    virtual void RoomAt();
    virtual void* GetRoomAtIndex(int index);
    virtual void* GetRoomById(int id);
    virtual void* GetLayoutChunk();
};
}

class RoomLayout {
public:
    char pad0[0x14];
    int roomId;
};

class CCArea {
public:
    char pad0[0x658];
    EC::ChunkManager* chunkManager;
    void* GetRoomById(int id);
};

// FUNCTION: 0x0067B430
void* CCArea::GetRoomById(int id)
{
    EC::ChunkManager* cm = chunkManager;
    if (cm != 0) {
        void* p = cm->GetLayoutChunk();
        if (p != 0 && ((RoomLayout*)cm->GetLayoutChunk())->roomId == id)
            return cm->GetLayoutChunk();
        int index = 0;
        int count = cm->GetRoomCount();
        if (count > 0) {
            do {
                void* r = cm->GetRoomAtIndex(index);
                if (r != 0 && ((RoomLayout*)r)->roomId == id)
                    return r;
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < count);
        }
    }
    return 0;
}
