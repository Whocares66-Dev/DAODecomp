#include "PlotManager.h"
#include "Plots.h"
#include "Gff4/StructReader.h"

inline Resources::~Resources() { Release(); }

static __forceinline bool PlotsHasFlag(Plots& plots, unsigned int plotIndex, int flagId)
{
    return plots.FindFlagStruct(plotIndex, flagId).dataPtr != 0;
}

// FUNCTION: 0x0075F640
bool PlotManager::HasFlag(void* plotGuid, int flag)
{
    bool result = false;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = PlotsHasFlag(plots, plot->a1, flag);
    }
    return result;
}
