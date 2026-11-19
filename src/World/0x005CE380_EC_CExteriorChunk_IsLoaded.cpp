// Candidate for 0x005CE380 EC::CExteriorChunk::IsLoaded. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class CExteriorChunk {
public:
    int pad0[0x264 / 4];
    int loadState;   // +0x264
    bool IsLoaded();
};
}

// FUNCTION: 0x005CE380
bool EC::CExteriorChunk::IsLoaded()
{
    return loadState == 1 ? true : false;
}
