class PlotManager {
public:
    char pad0[0x6c];
    PlotManager();
    bool LoadPlotResources();
};

#include "CCParty.h"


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
