// Candidate for 0x00403E30 EclipseGame::Restart. Check: python tools/daocheck.py <this file>

class CClientExoApp {
public:
    void AutosaveAndWaitForLoading();
};

extern CClientExoApp* g_clientExoApp;

class EclipseGame {
public:
    void Shutdown();
    void Restart(bool restart);
    static int s_exitCode;
    char pad0[0x1bc];
    unsigned int unk1BC;
    char pad1[0x1e0 - 0x1c0];
    unsigned char unk1E0;
};

// FUNCTION: 0x00403E30
void EclipseGame::Restart(bool restart)
{
    this->unk1E0 = 1;
    g_clientExoApp->AutosaveAndWaitForLoading();
    this->unk1E0 = 0;
    this->unk1BC = restart;
    s_exitCode = 999;
    Shutdown();
}
