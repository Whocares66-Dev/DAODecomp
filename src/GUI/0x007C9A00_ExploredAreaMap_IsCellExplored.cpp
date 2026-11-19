// Candidate for 0x007C9A00 ExploredAreaMap::IsCellExplored.

class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    int bitsSize;
    bool IsCellInGrid(const int* cell);
    void CellToBit(const int* cell, int* outByte, int* outBit);
    bool IsCellExplored(const int* cell);
};

// FUNCTION: 0x007C9A00
bool ExploredAreaMap::IsCellExplored(const int* cell)
{
    bool explored = false;
    int byteIndex;
    int bitIndex;
    if (IsCellInGrid(cell)) {
        CellToBit(cell, &byteIndex, &bitIndex);
        explored = (bits[byteIndex] & (unsigned char)(1 << bitIndex)) != 0;
    }
    return explored;
}
