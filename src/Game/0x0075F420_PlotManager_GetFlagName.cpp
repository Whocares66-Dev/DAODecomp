#include "PlotManager.h"
#include "Plots.h"

inline Resources::~Resources() { Release(); }

// FUNCTION: 0x0075F420
ECBase::ECString PlotManager::GetFlagName(void* plotGuid, int flagId)
{
    ECBase::ECString ret;
    PlotEntry* p = static_cast<PlotEntry*>(FindPlot(plotGuid));
    unsigned int index;
    if (p != 0 && (index = static_cast<unsigned int>(p->a0)) != 0xffffffff) {
        Resources local(resources[index]);
        ret.Assign(Plots(local.Data(), local.Size()).GetFlagName(p->a1, flagId));
    }
    return ret;
}
