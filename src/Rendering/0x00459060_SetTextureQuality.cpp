// Candidate for 0x00459060 SetTextureQuality.

namespace Eclipse {
struct IGraphicsInternal {
    void WaitForRenderThread();
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    void SetTextureQuality(int level);
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void SetMipSkip(int mipSkip);
    void ReloadTextures(bool all);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned char g_textureManagerCreated;
extern int g_textureQuality;

// FUNCTION: 0x00459060
void __cdecl SetTextureQuality(int level)
{
    g_graphics->WaitForRenderThread();
    g_textureQuality = level;
    if (g_textureManagerCreated != 0) {
        EclipseGame::Get()->SetTextureQuality(level);
        int skip = 2 + ((level != 0) ? -1 : 0);
        TexManager::TextureManager::Get()->SetMipSkip(skip);
        TexManager::TextureManager::Get()->ReloadTextures(false);
    }
}
