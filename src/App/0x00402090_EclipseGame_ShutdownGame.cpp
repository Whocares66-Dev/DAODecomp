// Candidate for 0x00402090 EclipseGame::ShutdownGame. Check: python tools/daocheck.py <this file>

#include <CNetLayer.h>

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
