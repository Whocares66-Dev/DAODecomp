namespace Pathfinding {
struct Grid {
    char pad0[0x28];
    int lightSubsetColumns;   // +0x28
    int lightSubsetRows;      // +0x2C
    char pad1[0x18];
    unsigned char* lightSubsets8;   // +0x48
    unsigned short* lightSubsets16; // +0x4C
    int lightSubsetShift;           // +0x50
    int GetLightSubset(int row, int column);
};
}

// FUNCTION: 0x00A49010
int Pathfinding::Grid::GetLightSubset(int row, int column)
{
    int iVar4 = row >> lightSubsetShift;
    int result = -1;
    int iVar5 = column >> lightSubsetShift;
    if (iVar4 < lightSubsetRows && iVar5 < lightSubsetColumns && iVar4 >= 0 && iVar5 >= 0) {
        int idx = lightSubsetColumns * iVar4 + iVar5;
        if (lightSubsets8 != 0) {
            unsigned char b = lightSubsets8[idx];
            if (b != 0xff) return b;
        } else if (lightSubsets16 != 0) {
            unsigned short v = lightSubsets16[idx];
            if (v != 0xff) result = v;
        }
    }
    return result;
}
