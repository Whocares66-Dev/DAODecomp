// Candidate for 0x007C9700 ExploredAreaMap::CellToClip.

class ExploredAreaMap {
public:
    char pad0[0x18];
    int width;
    int height;
    void CellToClip(const int* cell, float* clip);
};

// FUNCTION: 0x007C9700
void ExploredAreaMap::CellToClip(const int* cell, float* clip)
{
    clip[0] = (float)cell[0] / (float)width;
    clip[1] = (float)cell[1] / (float)height;
    clip[0] = clip[0] * 2.0 - 1.0;
    clip[1] = clip[1] * 2.0 - 1.0;
}
