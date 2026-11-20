class RoomMask {
public:
    bool IntersectsRoomMask(RoomMask* other);
    unsigned __int64 vis[2];
    unsigned __int64 own[2];
};

// FUNCTION: 0x0067A400
bool RoomMask::IntersectsRoomMask(RoomMask* other)
{
    for (int i = 0; i < 2; ++i) {
        if (other->own[i] & own[i]) return true;
    }
    return false;
}
