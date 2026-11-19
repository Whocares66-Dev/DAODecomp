// Candidate for 0x00844F60 TexManager::TextureManager::FlushPendingLoads. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace TexManager {

class PendingLoads {
public:
    void WaitAndClear();
};

class TextureManager {
public:
    int pad0[0xa4 / 4];
    PendingLoads* pendingLoads;
    void FlushPendingLoads();
};

}

// FUNCTION: 0x00844F60
void TexManager::TextureManager::FlushPendingLoads() {
    this->pendingLoads->WaitAndClear();
}
