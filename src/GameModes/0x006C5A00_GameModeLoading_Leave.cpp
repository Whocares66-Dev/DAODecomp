class GameMode {
public:
    void Leave(int arg);
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void FlushPendingLoads();
};
}

class GraphicsDevice;
class GuiSystem;

extern GraphicsDevice* g_graphics;

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GuiSystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    int pad0[0x14c / 4];
    int screen;
    void Leave(int arg);
};

// FUNCTION: 0x006C5A00
void GameModeLoading::Leave(int arg)
{
    void* gfx = g_graphics;
    ((void (__thiscall*)(void*, int))(*(void***)gfx)[0xf0 / 4])(gfx, 0);
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    tm->FlushPendingLoads();
    int s = screen;
    if (s != -1) {
        void* gui = g_clientExoApp->guiSystem;
        ((void (__thiscall*)(void*, int))(*(void***)gui)[0x38 / 4])(gui, s);
        screen = -1;
    }
    ((GameMode*)this)->Leave(arg);
}
