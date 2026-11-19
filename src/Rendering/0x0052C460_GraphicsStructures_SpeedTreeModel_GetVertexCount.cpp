namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0x1f4 / 4];
    unsigned int unk1F4;
    int pad1[(0x3b4 - 0x1f8) / 4];
    unsigned int unk3B4;
    int pad2[(0x574 - 0x3b8) / 4];
    unsigned int unk574;
    int pad3[(0x734 - 0x578) / 4];
    unsigned int unk734;
    int pad4[(0x8f4 - 0x738) / 4];
    unsigned int unk8F4;
    unsigned int GetVertexCount(int kind);
};

// FUNCTION: 0x0052C460
unsigned int SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind) {
    case 1:
        return unk1F4;
    case 2:
        return unk3B4;
    case 4:
        return unk574;
    case 8:
        return unk734;
    case 0x100:
        return unk8F4;
    }
    return 0;
}

}
