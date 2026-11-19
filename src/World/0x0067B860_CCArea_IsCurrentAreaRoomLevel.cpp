class CClientExoApp {
public:
    void* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

struct ChunkManager {
    int pad0[0x7C / 4];
    int unk7C;
};

class CCArea {
public:
    int pad0[0x658 / 4];
    ChunkManager* chunkManager;
    static bool IsCurrentAreaRoomLevel();
};

// FUNCTION: 0x0067B860
bool CCArea::IsCurrentAreaRoomLevel()
{
    CCArea* area = (CCArea*)g_clientExoApp->GetControlledCreatureArea();
    if (area != 0 && area->chunkManager != 0) {
        return area->chunkManager->unk7C == 2;
    }
    return false;
}
