// Candidate for 0x00402090 EclipseGame::ShutdownGame. Check: python tools/daocheck.py <this file>

#include <CNetLayer.h>

#include "CClientExoApp.h"



class Disposable {
public:
    virtual ~Disposable() {}
};

#include "EclipseGame.h"


// FUNCTION: 0x00402090
bool EclipseGame::ShutdownGame()
{
    CNetLayer* net = g_clientExoApp->netLayer;
    if (net != 0) {
        net->DisconnectIfConnected();
    }
    g_clientExoApp->ShutdownGame();
    if (timerB4 != 0) {
        delete timerB4;
    }
    timerB4 = 0;
    if (timerB8 != 0) {
        delete timerB8;
    }
    timerB8 = 0;
    return true;
}
