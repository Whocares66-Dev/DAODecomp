// Candidate for 0x007C96C0 ExploredAreaMap::CellToBit.

class ExploredAreaMap {
public:
    char pad0[0x18];
    int width;
    int height;
    void CellToBit(const int* cell, int* outByte, int* outBit);
};

// FUNCTION: 0x007C96C0
void ExploredAreaMap::CellToBit(const int* cell, int* outByte, int* outBit)
{
    int v = cell[1] * width + cell[0];
    *outByte = v / 8;
    *outBit = v % 8;
}
