class PlotManager {
public:
    char pad0[0x6c];
    PlotManager();
    bool LoadPlotResources();
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
    int EnsurePlotManager();
};

// FUNCTION: 0x0062EBC0
int CCParty::EnsurePlotManager()
{
    if (plotManager == 0) {
        plotManager = new PlotManager();
        if (plotManager != 0) {
            if (plotManager->LoadPlotResources()) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}
