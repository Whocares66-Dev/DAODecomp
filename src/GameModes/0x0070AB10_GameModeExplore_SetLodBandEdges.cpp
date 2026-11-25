// Candidate for 0x0070AB10 GameModeExplore::SetLodBandEdges. Check: python tools/daocheck.py <this file>

#include "GameModeExplore.h"
#include "LodManager.h"
#include "GameMode.h"

// keeps its own GameModeExplore: C2352 'GameMode::SetLodBandEdges' : illegal call of non-static member function


extern LodManager g_lodManager;

// FUNCTION: 0x0070AB10
void GameModeExplore::SetLodBandEdges()
{
    GameMode::SetLodBandEdges();
    g_lodManager.skipDistanceScale = true;
}
