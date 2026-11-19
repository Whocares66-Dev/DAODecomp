// Candidate for 0x00402090 EclipseGame::ShutdownGame. Check: python tools/daocheck.py <this file>

class CNetLayer {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4();
    virtual void DisconnectIfConnected();
};

class CClientExoApp {
public:
    char pad0[0xc8];
    CNetLayer* netLayer;
    void ShutdownGame();
};

extern CClientExoApp* g_clientExoApp;

class Disposable {
public:
    virtual ~Disposable() {}
};

class EclipseGame {
public:
    char pad0[0xb4];
    Disposable* unkB4;
    Disposable* unkB8;
    bool ShutdownGame();
};

// FUNCTION: 0x00402090
bool EclipseGame::ShutdownGame()
{
    CNetLayer* net = g_clientExoApp->netLayer;
    if (net != 0) {
        net->DisconnectIfConnected();
    }
    g_clientExoApp->ShutdownGame();
    if (unkB4 != 0) {
        delete unkB4;
    }
    unkB4 = 0;
    if (unkB8 != 0) {
        delete unkB8;
    }
    unkB8 = 0;
    return true;
}
