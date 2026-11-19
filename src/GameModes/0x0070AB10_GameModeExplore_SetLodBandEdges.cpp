// Candidate for 0x0070AB10 GameModeExplore::SetLodBandEdges. Check: python tools/daocheck.py <this file>

class GameMode {
public:
    void SetLodBandEdges();
};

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
