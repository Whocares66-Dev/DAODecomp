// Candidate for 0x0054F670 GraphicsStructures::Object::SetRoomIds.

namespace GraphicsStructures {
class Object {
public:
    void SetRoomIds(int roomId1, int roomId2);
private:
    int pad0[0x2FC / 4];
    int unk2FC;
    int unk300;
};
}

// FUNCTION: 0x0054F670
void GraphicsStructures::Object::SetRoomIds(int roomId1, int roomId2)
{
    unk2FC = roomId1;
    unk300 = roomId2;
}
