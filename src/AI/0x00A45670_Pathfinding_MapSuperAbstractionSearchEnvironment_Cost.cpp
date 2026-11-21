namespace Pathfinding {
class MapAbstraction {
public:
    void SuperEntranceCell(int block, int entrance, int* outColumn, int* outRow);
    int SuperBlockCells();
};

class Grid {
public:
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    int CellRingCounter(int row, int col);
};

class MapSuperAbstractionSearchEnvironment {
public:
    float Cost(unsigned a, unsigned b, unsigned c);
    int pad0[2];
    MapAbstraction* field_0x8;
    Grid* field_0xC;
};
}

// FUNCTION: 0x00A45670
float Pathfinding::MapSuperAbstractionSearchEnvironment::Cost(unsigned a, unsigned b, unsigned c)
{
    int local_8, local_4, local_10, local_c;
    field_0x8->SuperEntranceCell(a >> 16, a & 0xffff, &local_8, &local_4);
    field_0x8->SuperEntranceCell(b >> 16, b & 0xffff, &local_10, &local_c);
    int dx = local_8 > local_10 ? local_8 - local_10 : local_10 - local_8;
    int dy = local_4 > local_c ? local_4 - local_c : local_c - local_4;
    float r;
    if (dx > dy) {
        r = (float)dy * 1.4142135381698608 + (float)(dx - dy);
    } else {
        r = (float)dx * 1.4142135381698608 + (float)(dy - dx);
    }
    if (b == c || r == 0.0f) return r;
    {
        {
            int n = field_0xC->CellCounter(local_c, local_10);
            if (n != 0) {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
            if (field_0xC != 0 &&
                (field_0xC->CellKind(local_c, local_10) >= 8 ||
                 field_0xC->CellKind(local_c, local_10) == 6 ||
                 field_0xC->CellRingCounter(local_c, local_10) != 0)) {
                int s = field_0x8->SuperBlockCells();
                r = (float)(s * 2) + r;
            }
        }
    }
    return r;
}
