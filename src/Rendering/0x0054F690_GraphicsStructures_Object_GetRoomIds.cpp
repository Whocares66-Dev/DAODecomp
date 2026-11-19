// Candidate for 0x0054F690 GraphicsStructures::Object::GetRoomIds.

namespace GraphicsStructures {
class Object {
public:
    void GetRoomIds(int* roomId1, int* roomId2);
private:
    int pad0[0x2fc / 4];
    int unk2FC;
    int unk300;
};
}

// FUNCTION: 0x0054F690
void GraphicsStructures::Object::GetRoomIds(int* roomId1, int* roomId2)
{
    *roomId1 = unk2FC;
    *roomId2 = unk300;
}
