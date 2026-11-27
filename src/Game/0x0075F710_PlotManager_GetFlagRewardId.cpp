#include "PlotManager.h"
#include "Plots.h"

inline Resources::~Resources() { Release(); }

// FUNCTION: 0x0075F710
int PlotManager::GetFlagRewardId(void* plotGuid, int flag)
{
    int result = 0;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetFlagReward(plot->a1, flag);
    }
    return result;
}
