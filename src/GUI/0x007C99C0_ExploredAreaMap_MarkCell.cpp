// Candidate for 0x007C99C0 ExploredAreaMap::MarkCell.

class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    int bitsSize;
    bool IsCellInGrid(const int* cell);
    void CellToBit(const int* cell, int* outByte, int* outBit);
    void MarkCell(const int* cell);
};

// FUNCTION: 0x007C99C0
void ExploredAreaMap::MarkCell(const int* cell)
{
    int byteIndex;
    int bitIndex;
    if (IsCellInGrid(cell)) {
        CellToBit(cell, &byteIndex, &bitIndex);
        bits[byteIndex] |= (unsigned char)(1 << bitIndex);
    }
}
