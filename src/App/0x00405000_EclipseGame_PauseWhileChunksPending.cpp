namespace EC {
class ChunkManager {
public:
    bool HasPendingRooms();
};
}

class CCArea {
public:
    char pad0[0x658];
    EC::ChunkManager* chunkManager;
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
    void SetPaused(int a, int b);
    char pad0[0xd8];
    char pausedFlag;
};

class Stub {
public:
    char GetByte_0xC();
};

class EclipseGame {
public:
    void PauseWhileChunksPending();
    char pad0[0x20b];
    bool unk20b;
};

extern CClientExoApp* g_clientExoApp;
extern unsigned char g_areaChunkQueueEmpty;



// FUNCTION: 0x00405000
void EclipseGame::PauseWhileChunksPending()
{
    bool bVar1 = false;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0 && area->chunkManager != 0) {
            bVar1 = area->chunkManager->HasPendingRooms();
        }
    }
    g_areaChunkQueueEmpty = !bVar1;
    if (bVar1) {
        CClientExoApp* app = g_clientExoApp;
        if (((Stub*)&app->pausedFlag)->GetByte_0xC() == 0) {
            app->SetPaused(1, 0);
            this->unk20b = true;
        }
    } else {
        bool wasPaused = this->unk20b;
        if (wasPaused == true) {
            g_clientExoApp->SetPaused(0, 0);
            this->unk20b = !wasPaused;
        }
    }
}

