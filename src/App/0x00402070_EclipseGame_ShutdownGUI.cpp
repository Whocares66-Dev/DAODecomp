// Candidate for 0x00402070 EclipseGame::ShutdownGUI. Check: python tools/daocheck.py <this file>
class CClientExoApp {
public:
    void DestroyGUISystem();
};

extern CClientExoApp* g_clientExoApp;

class EclipseGame {
public:
    bool ShutdownGUI();
};

// FUNCTION: 0x00402070
bool EclipseGame::ShutdownGUI()
{
    g_clientExoApp->DestroyGUISystem();
    return true;
}
