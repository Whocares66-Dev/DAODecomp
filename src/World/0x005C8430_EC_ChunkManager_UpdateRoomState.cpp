// Candidate for 0x005C8430 EC::ChunkManager::UpdateRoomState.

namespace EC {
class ChunkManager;

class RoomStateListener {
public:
    virtual void vf0();
    virtual void Notify(ChunkManager* manager, void* unused, void* room, int* state);
};

class RoomStub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void UpdateRoom(int state, ChunkManager* manager, int flag);
};

class ChunkManager {
public:
    void UpdateRoomState(void* room, void* unused1, int unused2);
    char pad0[0x4e4];
    RoomStateListener* listener4E4;
};
}

// FUNCTION: 0x005C8430
void __thiscall EC::ChunkManager::UpdateRoomState(void* room, void* unused1, int unused2)
{
    int local = 1;
    if (listener4E4 != 0) {
        listener4E4->Notify(this, 0, room, &local);
    }
    static_cast<RoomStub*>(room)->UpdateRoom(local, this, 0);
}
