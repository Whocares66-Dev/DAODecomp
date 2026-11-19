// Candidate for 0x007C9800 ExploredAreaMap::CellToWorld.

class ExploredAreaMap {
public:
    float left;
    float bottom;
    float right;
    float top;
    int unk10;
    int unk14;
    int width;
    int height;
    void CellToWorld(const int* cell, float* outXY);
};

// FUNCTION: 0x007C9800
void ExploredAreaMap::CellToWorld(const int* cell, float* outXY)
{
    float y = (float)cell[1] / (float)height;
    float x = (float)cell[0] / (float)width;
    outXY[0] = (right - left) * x + left;
    outXY[1] = (top - bottom) * y + bottom;
}
