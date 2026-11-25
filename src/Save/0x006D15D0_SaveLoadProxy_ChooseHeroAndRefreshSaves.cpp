// Candidate for 0x006D15D0 SaveLoadProxy::ChooseHeroAndRefreshSaves. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "SaveLoadProxy.h"


// FUNCTION: 0x006D15D0
void SaveLoadProxy::ChooseHeroAndRefreshSaves()
{
    ChooseHero();
    RefreshSaves();
}
