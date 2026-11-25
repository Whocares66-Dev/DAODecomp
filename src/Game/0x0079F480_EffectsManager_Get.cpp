// Candidate for 0x0079F480 EffectsManager::Get. Check: python tools/daocheck.py <this file>

class EffectsManager;

#include "AIMaster.h"
#include "CClientExoApp.h"
#include "EffectsManager.h"


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x0079F480
void* EffectsManager::Get()
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        return ai->effectsManager;
    }
    return 0;
}
