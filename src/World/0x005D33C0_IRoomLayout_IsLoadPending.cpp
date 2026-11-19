// Candidate for 0x005D33C0 IRoomLayout::IsLoadPending. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class IRoomLayout {
public:
    bool IsLoadPending();
    int pad0[0x264 / 4];   // +0x00 .. +0x263
    int loadState;         // +0x264
};

// FUNCTION: 0x005D33C0
bool IRoomLayout::IsLoadPending()
{
    return loadState == 0;
}
