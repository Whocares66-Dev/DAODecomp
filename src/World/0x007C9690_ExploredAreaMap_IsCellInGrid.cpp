// Candidate for 0x007C9690 ExploredAreaMap::IsCellInGrid.

class ExploredAreaMap {
public:
    char pad0[0x18];
    int width;
    int height;
    int IsCellInGrid(const int* cell);
};

// FUNCTION: 0x007C9690
int ExploredAreaMap::IsCellInGrid(const int* cell)
{
    if (cell[0] >= 0 && cell[1] >= 0 && cell[0] < width && cell[1] < height) {
        return 1;
    }
    return 0;
}
