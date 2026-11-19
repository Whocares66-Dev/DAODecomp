namespace EC {
class ChunkManager {
public:
    int pad0[0x7c / 4];
    int layoutType;
};
}

class CCArea {
public:
    int pad0[0x658 / 4];
    EC::ChunkManager* chunkManager;
    bool IsChunkedLayout();
};

// FUNCTION: 0x0067B4D0
bool CCArea::IsChunkedLayout()
{
    if (chunkManager != 0) {
        return chunkManager->layoutType == 1 ? true : false;
    }
    return false;
}
