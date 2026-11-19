// Candidate for 0x0067B200 CCArea::UpdateLayout. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ChunkManager {
public:
    void Update();
};
}

class CCArea {
public:
    int pad0[0x658 / 4];
    EC::ChunkManager* chunkManager;
    void UpdateLayout();
};

// FUNCTION: 0x0067B200
void CCArea::UpdateLayout()
{
    chunkManager->Update();
}
