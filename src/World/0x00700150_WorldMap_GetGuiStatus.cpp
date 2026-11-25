// Candidate for 0x00700150 WorldMap::GetGuiStatus. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


#include "WorldMap.h"


// FUNCTION: 0x00700150
int WorldMap::GetGuiStatus() {
    return guiStatus.Get();
}
