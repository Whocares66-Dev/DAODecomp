#include "PlotManager.h"
#include "Plots.h"

inline Resources::~Resources() { Release(); }

// FUNCTION: 0x0075F350
bool PlotManager::GetPlotAllowPausing(void* plotGuid)
{
    bool result = false;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetPlotAllowPausing(plot->a1);
    }
    return result;
}
