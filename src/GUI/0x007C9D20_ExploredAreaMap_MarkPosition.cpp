// Candidate for 0x007C9D20 ExploredAreaMap::MarkPosition.

class ExploredAreaMap {
public:
    char pad0[0x20];
    int lastCellX;
    int lastCellY;
    void WorldToCell(const float* worldXY, int* outCell);
    void MarkCell(const int* cell);
    void MarkPosition(const float* position);
};

// FUNCTION: 0x007C9D20
void ExploredAreaMap::MarkPosition(const float* position)
{
    int cell[2];
    cell[0] = 0;
    cell[1] = 0;
    WorldToCell(position, cell);
    if (cell[0] != lastCellX || cell[1] != lastCellY) {
        lastCellY = cell[1];
        lastCellX = cell[0];
        MarkCell(cell);
    }
}
