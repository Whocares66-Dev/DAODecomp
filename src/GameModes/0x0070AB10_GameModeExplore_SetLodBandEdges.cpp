// Candidate for 0x0070AB10 GameModeExplore::SetLodBandEdges. Check: python tools/daocheck.py <this file>

class GameMode {
public:
    void SetLodBandEdges();
};

// keeps its own GameModeExplore: C2352 'GameMode::SetLodBandEdges' : illegal call of non-static member function
class GameModeExplore : public GameMode {
public:
    void SetLodBandEdges();
};

class LodManager {
public:
    char pad0[0x29];
    bool skipDistanceScale;
};

extern LodManager g_lodManager;

// FUNCTION: 0x0070AB10
void GameModeExplore::SetLodBandEdges()
{
    GameMode::SetLodBandEdges();
    g_lodManager.skipDistanceScale = true;
}
