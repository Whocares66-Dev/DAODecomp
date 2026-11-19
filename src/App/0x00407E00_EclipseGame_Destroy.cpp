// Candidate for 0x00407E00 EclipseGame::Destroy. Check: python tools/daocheck.py <this file>

class EclipseGame {
public:
    ~EclipseGame();
    static void Destroy();
};

extern EclipseGame* g_eclipseGame;

// FUNCTION: 0x00407E00
void __cdecl EclipseGame::Destroy(void)
{
    if (g_eclipseGame != 0) {
        delete g_eclipseGame;
        g_eclipseGame = 0;
    }
}
