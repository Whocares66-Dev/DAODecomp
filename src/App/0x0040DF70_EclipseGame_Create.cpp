// Candidate for 0x0040DF70 EclipseGame::Create.

class EclipseGame {
public:
    EclipseGame(void* platform);
    static void* Create(void* platform);
    void Shutdown();
    void Restart(bool restart);
    static int s_exitCode;
    char pad0[0x1bc];
    unsigned int unk1BC;
    char pad1[0x1e0 - 0x1c0];
    unsigned char unk1E0;
    char pad2[0x280 - 0x1e1];
};

extern EclipseGame* g_eclipseGame;

// FUNCTION: 0x0040DF70
void* EclipseGame::Create(void* platform)
{
    EclipseGame* p = new EclipseGame(platform);
    g_eclipseGame = p;
    return p;
}
