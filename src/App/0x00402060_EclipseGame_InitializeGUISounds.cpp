// Candidate for 0x00402060 EclipseGame::InitializeGUISounds. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CClientExoApp {
public:
    bool InitializeGUISounds();
};

extern CClientExoApp* g_clientExoApp;

class EclipseGame {
public:
    bool InitializeGUISounds();
};

// FUNCTION: 0x00402060
bool EclipseGame::InitializeGUISounds()
{
    return g_clientExoApp->InitializeGUISounds();
}
