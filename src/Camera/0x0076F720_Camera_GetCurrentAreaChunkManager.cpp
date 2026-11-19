// Candidate for 0x0076F720 Camera::GetCurrentAreaChunkManager.

class CArea {
public:
    char pad0[0x658];
    void* chunkManager;
};

class CCModule {
public:
    CArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class Camera {
public:
    static void* GetCurrentAreaChunkManager();
};

// FUNCTION: 0x0076F720
void* Camera::GetCurrentAreaChunkManager()
{
    void* result = 0;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CArea* area = module->CurrentArea();
        if (area != 0) {
            result = area->chunkManager;
        }
    }
    return result;
}
