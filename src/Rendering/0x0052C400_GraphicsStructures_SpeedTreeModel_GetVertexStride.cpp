namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0x1f0 / 4];
    unsigned int geom1f0;
    int pad1[0x1bc / 4];
    unsigned int geom3b0;
    int pad2[0x1bc / 4];
    unsigned int geom570;
    int pad3[0x1bc / 4];
    unsigned int geom730;
    int pad4[0x1bc / 4];
    unsigned int geom8f0;
    unsigned int GetVertexStride(int kind);
};

// FUNCTION: 0x0052C400
unsigned int SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind) {
    case 4:
        return geom570;
    case 1:
        return geom1f0;
    case 2:
        return geom3b0;
    case 8:
        return geom730;
    case 0x100:
        return geom8f0;
    }
    return 0;
}

}
