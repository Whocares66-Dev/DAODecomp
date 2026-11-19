// Candidate for 0x005CFBD0 EC::ChunkManager::ResetAtmosphere. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ChunkManager {
public:
    int pad0[0xA8];
    int areaAtmosphere;
    void SetAtmosphere(void* src);
    void ResetAtmosphere();
};
}

// FUNCTION: 0x005CFBD0
void EC::ChunkManager::ResetAtmosphere()
{
    SetAtmosphere(&this->areaAtmosphere);
}
