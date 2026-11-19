// Candidate for 0x007C9DE0 ExploredAreaMap::MakeCurrent.

class ExploredAreaMap {
public:
    int pad0[8];
    int lastCellX;
    int lastCellY;
    static ExploredAreaMap* s_current;
    void RequestMaskRepaint();
    void MakeCurrent();
};

// FUNCTION: 0x007C9DE0
void ExploredAreaMap::MakeCurrent()
{
    s_current = this;
    lastCellX = -1;
    lastCellY = -1;
    RequestMaskRepaint();
}
