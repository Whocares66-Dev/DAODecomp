// Candidate for 0x00691E70 GameModeCutscene::SetLodBandEdges.

class LodManager {
public:
    char pad0[0x29];
    bool skipDistanceScale;
    void SetBandEdge(unsigned int band, float edge, float far);
};

extern LodManager g_lodManager;
extern float DAT_00ae72f8;
extern float DAT_00b0e6b0;
extern float DAT_00b0e6b4;

class GameModeCutscene {
public:
    void SetLodBandEdges();
};

// FUNCTION: 0x00691E70
void GameModeCutscene::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, DAT_00b0e6b4, DAT_00ae72f8);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, DAT_00b0e6b0, DAT_00ae72f8);
    g_lodManager.skipDistanceScale = false;
}
